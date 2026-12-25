#include <Arduino.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

const byte ENA = 9;
const byte IN1 = 7;
const byte IN2 = 8;
const byte ENC_A = 2;
const byte ENC_B = 3;

// Encoder calibration (4x quadrature counts per output-shaft revolution)
const float CPR = 1040.0f;

// PID gains: initial tuning values, not guaranteed optimal
float Kp = 0.25f;
float Ki = 0.0f;
float Kd = 0.075f;
int minPWM = 120;
int maxPWM = 130;

const long TOLERANCE_COUNTS = 2;
const unsigned long CONTROL_MS = 5;
const unsigned long SETTLE_MS = 300;
const unsigned long MOVE_TIMEOUT_MS = 12000;
const unsigned long STALL_TIMEOUT_MS = 1000;
const unsigned long BRAKE_RELEASE_MS = 300;
const long MIN_COUNT = -280; // ~0 degrees with margin, reference=90 degrees
const long MAX_COUNT = 800;  // ~360 degrees with margin
const long MAX_OVERSHOOT_COUNTS = 60;

volatile long encoderCount = 0;
volatile byte lastAB = 0;
const int8_t quadratureTable[16] = {
   0,  1, -1,  0,
  -1,  0,  0,  1,
   1,  0,  0, -1,
   0, -1,  1,  0
};

void encoderISR() {
  byte a = digitalRead(ENC_A);
  byte b = digitalRead(ENC_B);
  byte currentAB = (a << 1) | b;
  byte transition = (lastAB << 2) | currentAB;
  encoderCount += quadratureTable[transition];
  lastAB = currentAB;
}

long getCount() {
  noInterrupts();
  long n = encoderCount;
  interrupts();
  return n;
}

long angleToCount(float angle) {
  return lroundf((angle - 90.0f) * CPR / 360.0f);
}

float countToAngle(long count) {
  return 90.0f + count * (360.0f / CPR);
}

int appliedPWM = 0;
void coastMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  appliedPWM = 0;
}

// Electrical braking: both bridge inputs LOW, ENA enabled
void brakeMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);
  appliedPWM = 0;
}

void driveMotor(int direction, int pwm) {
  analogWrite(ENA, 0);
  digitalWrite(IN1, direction > 0 ? HIGH : LOW);
  digitalWrite(IN2, direction > 0 ? LOW : HIGH);
  appliedPWM = constrain(pwm, 0, 255);
  analogWrite(ENA, appliedPWM);
}

enum State { IDLE, MOVING, STOPPING, FAULTED };
State state = IDLE;
bool referenceSet = false;
bool faultBrakeReleased = false;

long targetCount = 0;
long previousCount = 0;
float targetAngle = 90.0f;
float velocity = 0.0f; // measured encoder counts per second
float integral = 0.0f;
int initialDirection = 1;

unsigned long moveStart = 0;
unsigned long lastMovement = 0;
unsigned long lastControl = 0;
unsigned long settleStart = 0;
unsigned long brakeStart = 0;
unsigned long lastPrint = 0;

void stopControl() {
  brakeMotor();
  state = STOPPING;
  brakeStart = millis();
  integral = 0.0f;
  settleStart = 0;
}

void fault(const __FlashStringHelper *message) {
  brakeMotor();
  state = FAULTED;
  brakeStart = millis();
  faultBrakeReleased = false;
  Serial.print(F("FAULT: "));
  Serial.println(message);
}

void moveToAngle(float angle) {
  if (!referenceSet) {
    Serial.println(F("Place shaft at 90 degrees and send z first."));
    return;
  }
  if (state != IDLE) {
    Serial.println(F("Motor busy or faulted. Send s and wait for STOPPED."));
    return;
  }
  if (angle < 0.0f || angle > 360.0f) {
    Serial.println(F("Angle must be between 0 and 360."));
    return;
  }

  targetAngle = angle;
  targetCount = angleToCount(angle);
  long current = getCount();
  initialDirection = targetCount >= current ? 1 : -1;
  previousCount = current;
  velocity = 0.0f;
  integral = 0.0f;
  settleStart = 0;
  moveStart = millis();
  lastMovement = moveStart;
  lastControl = moveStart;
  state = MOVING;
  Serial.print(F("Moving to "));
  Serial.print(targetAngle, 2);
  Serial.println(F(" degrees"));
}

void printStatus() {
  long count = getCount();
  float actual = countToAngle(count);
  Serial.print(F("Target:")); Serial.print(targetAngle, 2);
  Serial.print(F(" Actual:")); Serial.print(actual, 2);
  Serial.print(F(" Error:")); Serial.print(targetAngle - actual, 2);
  Serial.print(F(" Count:")); Serial.print(count);
  Serial.print(F(" Speed:")); Serial.print(velocity, 1);
  Serial.print(F(" PWM:")); Serial.print(appliedPWM);
  Serial.print(F(" State:"));
  switch (state) {
    case IDLE: Serial.println(F("IDLE")); break;
    case MOVING: Serial.println(F("MOVING")); break;
    case STOPPING: Serial.println(F("STOPPING")); break;
    case FAULTED: Serial.println(F("FAULT")); break;
  }
}

void printSettings() {
  Serial.print(F("CPR=")); Serial.println(CPR, 1);
  Serial.print(F("Kp=")); Serial.print(Kp, 4);
  Serial.print(F(" Ki=")); Serial.print(Ki, 4);
  Serial.print(F(" Kd=")); Serial.println(Kd, 4);
  Serial.print(F("minPWM=")); Serial.print(minPWM);
  Serial.print(F(" maxPWM=")); Serial.println(maxPWM);
}

bool parseFloat(const char *s, float &value) {
  char *end;
  double n = strtod(s, &end);
  if (end == s || *end != '\0' || isnan(n) || isinf(n)) return false;
  value = (float)n;
  return true;
}

void processCommand(const char *cmd) {
  if (strcmp(cmd, "s") == 0) {
    stopControl();
    Serial.println(F("Stopping motor..."));
  }
  else if (strcmp(cmd, "z") == 0) {
    if (state != IDLE) {
      Serial.println(F("Stop and wait until IDLE before zeroing."));
      return;
    }
    coastMotor();
    noInterrupts(); encoderCount = 0; interrupts();
    targetAngle = 90.0f;
    targetCount = 0;
    previousCount = 0;
    velocity = 0.0f;
    integral = 0.0f;
    referenceSet = true;
    Serial.println(F("Reference set: current output position = 90 degrees."));
  }
  else if (strcmp(cmd, "p") == 0) {
    printStatus();
    printSettings();
  }
  else if (strcmp(cmd, "help") == 0) {
    Serial.println(F("z: Set current stationary position to 90 degrees"));
    Serial.println(F("0..360: Move to that angle"));
    Serial.println(F("s: Stop / clear fault (wait for IDLE)"));
    Serial.println(F("p: Print position and settings"));
    Serial.println(F("kp 0.25 | ki 0 | kd 0.075"));
    Serial.println(F("min 120 | max 130"));
  }
  else if (strncmp(cmd, "kp ", 3) == 0 ||
           strncmp(cmd, "ki ", 3) == 0 ||
           strncmp(cmd, "kd ", 3) == 0 ||
           strncmp(cmd, "min ", 4) == 0 ||
           strncmp(cmd, "max ", 4) == 0) {
    if (state != IDLE) {
      Serial.println(F("Stop before changing tuning values."));
      return;
    }
    bool pwmSetting = (strncmp(cmd, "min ", 4) == 0 ||
                       strncmp(cmd, "max ", 4) == 0);
    float v;
    if (!parseFloat(cmd + (pwmSetting ? 4 : 3), v)) {
      Serial.println(F("Invalid value."));
      return;
    }
    if (strncmp(cmd, "kp ", 3) == 0 && v >= 0 && v <= 5) Kp = v;
    else if (strncmp(cmd, "ki ", 3) == 0 && v >= 0 && v <= 1) Ki = v;
    else if (strncmp(cmd, "kd ", 3) == 0 && v >= 0 && v <= 2) Kd = v;
    else if (strncmp(cmd, "min ", 4) == 0 && v >= 100 && v <= maxPWM) minPWM = (int)v;
    else if (strncmp(cmd, "max ", 4) == 0 && v >= minPWM && v <= 150) maxPWM = (int)v;
    else {
      Serial.println(F("Value out of range."));
      return;
    }
    integral = 0.0f;
    printSettings();
  }
  else {
    float angle;
    if (parseFloat(cmd, angle) && angle >= 0 && angle <= 360) {
      moveToAngle(angle);
    } else {
      Serial.println(F("Unknown command; type help."));
    }
  }
}

char commandBuffer[32];
byte commandLength = 0;
bool commandOverflow = false;

void readCommands() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\r' || ch == '\n') {
      if (commandOverflow) Serial.println(F("Command too long."));
      else if (commandLength > 0) {
        commandBuffer[commandLength] = '\0';
        processCommand(commandBuffer);
      }
      commandLength = 0;
      commandOverflow = false;
    }
    else if (!commandOverflow) {
      if (commandLength < sizeof(commandBuffer) - 1)
        commandBuffer[commandLength++] = ch;
      else commandOverflow = true;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  coastMotor();
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  lastAB = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  attachInterrupt(digitalPinToInterrupt(ENC_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), encoderISR, CHANGE);
  lastControl = millis();
  Serial.println(F("PID DC MOTOR CONTROLLER READY"));
  Serial.println(F("4X quadrature encoder, reference angle = 90 degrees"));
  Serial.println(F("Type help for commands"));
  printSettings();
}

void loop() {
  readCommands();
  unsigned long now = millis();

  if (now - lastControl >= CONTROL_MS) {
    float dt = (now - lastControl) / 1000.0f;
    lastControl = now;
    long position = getCount();
    float rawVelocity = (position - previousCount) / dt;
    velocity = 0.65f * velocity + 0.35f * rawVelocity;
    if (position != previousCount) lastMovement = now;
    previousCount = position;

    if (state == MOVING) {
      long error = targetCount - position;
      long overshoot = (position - targetCount) * initialDirection;

      if (position < MIN_COUNT || position > MAX_COUNT ||
          overshoot > MAX_OVERSHOOT_COUNTS) {
        fault(F("Position limit / overshoot"));
      }
      else if (now - moveStart > MOVE_TIMEOUT_MS) {
        fault(F("Movement timeout"));
      }
      else if (appliedPWM > 0 && now - lastMovement > STALL_TIMEOUT_MS) {
        fault(F("Encoder not moving"));
      }
      else if (labs(error) <= TOLERANCE_COUNTS && fabs(velocity) < 60.0f) {
        brakeMotor();
        if (settleStart == 0) settleStart = now;
        if (now - settleStart >= SETTLE_MS) {
          coastMotor();
          state = IDLE;
          integral = 0;
          Serial.println(F("TARGET REACHED"));
          printStatus();
        }
      }
      else {
        settleStart = 0;
        float nextIntegral = constrain(integral + error * dt, -120.0f, 120.0f);
        float output = Kp * error + Ki * nextIntegral - Kd * velocity;
        float stoppingDistance = fabs(velocity) * 0.045f;
        bool approaching = velocity * error > 0;
        bool reversingFast = output * velocity < 0 && fabs(velocity) > 140.0f;

        if (labs(error) <= TOLERANCE_COUNTS ||
            (approaching && fabs(error) <= stoppingDistance) ||
            reversingFast || output * error <= 0) {
          brakeMotor();
        } else {
          int pwm = constrain(minPWM + (int)fabs(output), minPWM, maxPWM);
          driveMotor(output > 0 ? 1 : -1, pwm);
          if (pwm < maxPWM) integral = nextIntegral; // anti-windup
        }
      }
    }
  }

  if (state == STOPPING && now - brakeStart >= BRAKE_RELEASE_MS) {
    coastMotor();
    state = IDLE;
    Serial.println(F("STOPPED"));
  }
  if (state == FAULTED && !faultBrakeReleased &&
      now - brakeStart >= BRAKE_RELEASE_MS) {
    coastMotor();
    faultBrakeReleased = true;
  }

  if (now - lastPrint >= 250) {
    lastPrint = now;
    if (referenceSet) printStatus();
  }
}
