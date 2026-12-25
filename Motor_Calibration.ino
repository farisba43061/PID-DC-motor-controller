#include <Arduino.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Arduino UNO + L298N + two-channel quadrature encoder
const byte ENA = 9, IN1 = 7, IN2 = 8;
const byte ENC_A = 2, ENC_B = 3;

// Conservative test settings. PID is NOT used.
int motorPWM = 130;
const unsigned long DEFAULT_RUN_MS = 40;
const unsigned long BRAKE_MS = 250;
const unsigned long SETTLE_MS = 200;
const long MAX_RUN_COUNTS = 180;  // Software safeguard, not a physical limit

// 4x quadrature decoder
volatile long count4x = 0;
volatile long count1x = 0;
volatile unsigned long invalidTransitions = 0;
volatile byte previousAB = 0;

const int8_t quadratureTable[16] = {
   0,  1, -1,  0,
  -1,  0,  0,  1,
   1,  0,  0, -1,
   0, -1,  1,  0
};

void encoderISR() {
  byte ab = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  byte index = (previousAB << 2) | ab;
  int8_t step = quadratureTable[index];

  if ((previousAB ^ ab) == 3) invalidTransitions++;
  count4x += step;

  // Old 1x method: rising edges on channel A only
  if (!(previousAB & 2) && (ab & 2)) count1x += step;
  previousAB = ab;
}

struct EncoderData {
  long x4;
  long x1;
  unsigned long invalid;
};

EncoderData readEncoder() {
  EncoderData r;
  noInterrupts();
  r.x4 = count4x;
  r.x1 = count1x;
  r.invalid = invalidTransitions;
  interrupts();
  return r;
}

void coastMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void brakeMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 255);  // L298N electrical braking
}

void driveMotor(int direction) {
  analogWrite(ENA, 0);
  digitalWrite(IN1, direction > 0 ? HIGH : LOW);
  digitalWrite(IN2, direction > 0 ? LOW : HIGH);
  analogWrite(ENA, motorPWM);
}

enum State { IDLE, RUNNING, BRAKING, SETTLING, STOPPING };
State state = IDLE;

float calibratedCPR = 0.0f;  // Determined by the 'c N' command
EncoderData runStartData, brakeData;
unsigned long runStartMS = 0, actualRunMS = 0, phaseStartMS = 0;
unsigned long requestedRunMS = DEFAULT_RUN_MS;
int testPWM = 130;

void printEncoder() {
  EncoderData e = readEncoder();
  Serial.println(F("--- ENCODER ---"));
  Serial.print(F("Count 4X: ")); Serial.println(e.x4);
  Serial.print(F("Count 1X: ")); Serial.println(e.x1);
  Serial.print(F("Invalid transitions: ")); Serial.println(e.invalid);
}

void resetEncoder() {
  if (state != IDLE) {
    Serial.println(F("Wait until motor is stopped."));
    return;
  }
  noInterrupts();
  count4x = 0;
  count1x = 0;
  invalidTransitions = 0;
  interrupts();
  Serial.println(F("Encoder counts reset. Mark the shaft and rotate N full turns."));
}

void calculateCPR(long revolutions) {
  if (state != IDLE || revolutions < 1 || revolutions > 20) {
    Serial.println(F("Use c 1, c 3, etc. while stopped (1 to 20 turns)."));
    return;
  }
  EncoderData e = readEncoder();
  calibratedCPR = fabs((float)e.x4) / revolutions;
  Serial.print(F("Measured 4X CPR = "));
  Serial.println(calibratedCPR, 2);
  Serial.print(F("Degrees/count = "));
  if (calibratedCPR > 0) Serial.println(360.0f / calibratedCPR, 5);
  else Serial.println(F("N/A: no encoder movement"));
  Serial.print(F("Invalid transitions = ")); Serial.println(e.invalid);
}

void startTest(int direction, unsigned long duration) {
  if (state != IDLE) {
    Serial.println(F("Finish current test first."));
    return;
  }
  requestedRunMS = duration;
  testPWM = motorPWM;
  Serial.print(F("Running "));
  Serial.print(direction > 0 ? F("forward") : F("backward"));
  Serial.print(F(" at PWM ")); Serial.print(testPWM);
  Serial.print(F(" for ")); Serial.print(duration);
  Serial.println(F(" ms maximum"));

  runStartData = readEncoder();
  runStartMS = millis();
  driveMotor(direction);
  state = RUNNING;
}

void endDrive() {
  if (state != RUNNING) return;
  brakeMotor();
  brakeData = readEncoder();
  actualRunMS = millis() - runStartMS;
  phaseStartMS = millis();
  state = BRAKING;
}

void printResults() {
  EncoderData end = readEncoder();
  long runCounts = brakeData.x4 - runStartData.x4;
  long brakeCounts = end.x4 - brakeData.x4;
  float countsPerSecond = actualRunMS > 0
      ? fabs((float)runCounts) * 1000.0f / actualRunMS : 0;

  Serial.println(F("--- MOTOR CALIBRATION RESULTS ---"));
  Serial.print(F("PWM: ")); Serial.println(testPWM);
  Serial.print(F("Run time (ms): ")); Serial.println(actualRunMS);
  Serial.print(F("Counts during drive: ")); Serial.println(runCounts);
  Serial.print(F("Average speed (counts/s): ")); Serial.println(countsPerSecond, 2);
  Serial.print(F("Net counts after braking began: ")); Serial.println(brakeCounts);
  Serial.print(F("Total movement (counts): "));
  Serial.println(end.x4 - runStartData.x4);
  Serial.print(F("Invalid transitions during test: "));
  Serial.println(end.invalid - runStartData.invalid);
  if (calibratedCPR > 0) {
    Serial.print(F("Estimated average output RPM: "));
    Serial.println(countsPerSecond * 60.0f / calibratedCPR, 2);
    Serial.print(F("Net stopping angle (deg): "));
    Serial.println(fabs((float)brakeCounts) * 360.0f / calibratedCPR, 2);
  } else {
    Serial.println(F("Run c N after encoder calibration to show RPM/degrees."));
  }
  Serial.println(F("---------------------------------"));
}

bool parseLong(const char *s, long &value) {
  char *end;
  value = strtol(s, &end, 10);
  return end != s && *end == '\0';
}

void processCommand(const char *cmd) {
  if (strcmp(cmd, "s") == 0) {
    if (state == RUNNING) endDrive();
    else {
      brakeMotor();
      phaseStartMS = millis();
      state = STOPPING;
    }
    Serial.println(F("Stop requested"));
  }
  else if (strcmp(cmd, "z") == 0) resetEncoder();
  else if (strcmp(cmd, "p") == 0) printEncoder();
  else if (strncmp(cmd, "c ", 2) == 0) {
    long n;
    if (parseLong(cmd + 2, n)) calculateCPR(n);
    else Serial.println(F("Example: c 3"));
  }
  else if (strncmp(cmd, "v ", 2) == 0) {
    long pwm;
    if (state != IDLE) Serial.println(F("Motor must be stopped."));
    else if (!parseLong(cmd + 2, pwm) || pwm < 100 || pwm > 150)
      Serial.println(F("PWM range: 100 to 150"));
    else {
      motorPWM = (int)pwm;
      Serial.print(F("PWM set to ")); Serial.println(motorPWM);
    }
  }
  else if (cmd[0] == 'f' || cmd[0] == 'b') {
    long duration = DEFAULT_RUN_MS;
    if (cmd[1] != '\0' && (cmd[1] != ' ' || !parseLong(cmd + 2, duration))) {
      Serial.println(F("Use f 40 or b 40"));
      return;
    }
    if (duration < 10 || duration > 100) {
      Serial.println(F("Duration must be 10 to 100 ms"));
      return;
    }
    startTest(cmd[0] == 'f' ? 1 : -1, (unsigned long)duration);
  }
  else {
    Serial.println(F("Commands: z, p, c 1, c 3, v 130, f 40, b 40, s"));
  }
}

char commandBuffer[24];
byte commandLength = 0;
bool overflow = false;

void readSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (overflow) Serial.println(F("Command too long"));
      else if (commandLength > 0) {
        commandBuffer[commandLength] = '\0';
        processCommand(commandBuffer);
      }
      commandLength = 0;
      overflow = false;
    } else if (!overflow) {
      if (commandLength < sizeof(commandBuffer) - 1)
        commandBuffer[commandLength++] = c;
      else overflow = true;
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
  previousAB = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  attachInterrupt(digitalPinToInterrupt(ENC_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), encoderISR, CHANGE);

  Serial.println(F("DC MOTOR CALIBRATION - NO PID"));
  Serial.println(F("115200 baud; New Line"));
  Serial.println(F("z=reset counts, p=print, c 1=calculate CPR for 1 turn"));
  Serial.println(F("v 130=set PWM, f 40=forward, b 40=backward, s=stop"));
}

void loop() {
  readSerial();
  unsigned long now = millis();

  if (state == RUNNING) {
    if (now - runStartMS >= requestedRunMS ||
        labs(readEncoder().x4 - runStartData.x4) >= MAX_RUN_COUNTS)
      endDrive();
  }
  else if (state == BRAKING && now - phaseStartMS >= BRAKE_MS) {
    coastMotor();
    phaseStartMS = now;
    state = SETTLING;
  }
  else if (state == SETTLING && now - phaseStartMS >= SETTLE_MS) {
    state = IDLE;
    printResults();
  }
  else if (state == STOPPING && now - phaseStartMS >= BRAKE_MS) {
    coastMotor();
    state = IDLE;
    Serial.println(F("Stopped"));
  }
}
