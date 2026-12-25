
---

# 2) SVG electronics connection diagram

You can paste this directly into the README under the **Electronics Connection Diagram** section.

```svg
<svg width="1100" height="700" viewBox="0 0 1100 700" xmlns="http://www.w3.org/2000/svg">
  <style>
    .box { fill:#111827; stroke:#60a5fa; stroke-width:2; rx:14; ry:14; }
    .smallbox { fill:#1f2937; stroke:#93c5fd; stroke-width:2; rx:10; ry:10; }
    .title { fill:#f9fafb; font-size:24px; font-family:Arial, sans-serif; font-weight:bold; }
    .label { fill:#e5e7eb; font-size:18px; font-family:Arial, sans-serif; }
    .pin { fill:#d1d5db; font-size:16px; font-family:Arial, sans-serif; }
    .wire { stroke-width:4; fill:none; }
    .sig { stroke:#22c55e; }
    .pwr { stroke:#ef4444; }
    .gnd { stroke:#f59e0b; }
    .motor { stroke:#a855f7; }
    .note { fill:#cbd5e1; font-size:15px; font-family:Arial, sans-serif; }
  </style>

  <text x="350" y="40" class="title">PID DC Motor Controller - Electronics Connection Diagram</text>

  <!-- Arduino -->
  <rect x="60" y="120" width="300" height="420" class="box"/>
  <text x="145" y="160" class="title">Arduino UNO</text>

  <text x="90" y="220" class="pin">D9  - ENA (PWM)</text>
  <text x="90" y="260" class="pin">D7  - IN1</text>
  <text x="90" y="300" class="pin">D8  - IN2</text>
  <text x="90" y="340" class="pin">D2  - Encoder A</text>
  <text x="90" y="380" class="pin">D3  - Encoder B</text>
  <text x="90" y="440" class="pin">5V  - Encoder VCC</text>
  <text x="90" y="480" class="pin">GND - Common Ground</text>

  <!-- L298N -->
  <rect x="450" y="120" width="280" height="250" class="box"/>
  <text x="545" y="160" class="title">L298N Driver</text>

  <text x="480" y="220" class="pin">ENA</text>
  <text x="480" y="255" class="pin">IN1</text>
  <text x="480" y="290" class="pin">IN2</text>
  <text x="480" y="325" class="pin">GND</text>

  <text x="610" y="220" class="pin">OUT1</text>
  <text x="610" y="255" class="pin">OUT2</text>
  <text x="610" y="290" class="pin">+12V</text>

  <!-- Encoder -->
  <rect x="450" y="430" width="280" height="180" class="smallbox"/>
  <text x="535" y="470" class="title">Quadrature Encoder</text>

  <text x="480" y="520" class="pin">Channel A</text>
  <text x="480" y="550" class="pin">Channel B</text>
  <text x="480" y="580" class="pin">VCC</text>
  <text x="480" y="610" class="pin">GND</text>

  <!-- Motor -->
  <rect x="830" y="150" width="200" height="150" class="smallbox"/>
  <text x="875" y="190" class="title">DC Geared Motor</text>
  <text x="860" y="240" class="pin">Motor Terminal 1</text>
  <text x="860" y="275" class="pin">Motor Terminal 2</text>

  <!-- Power Supply -->
  <rect x="820" y="420" width="220" height="140" class="smallbox"/>
  <text x="860" y="460" class="title">12V Power Supply</text>
  <text x="850" y="510" class="pin">+12V Output</text>
  <text x="850" y="540" class="pin">GND</text>

  <!-- Wires Arduino -> L298N -->
  <line x1="320" y1="215" x2="450" y2="215" class="wire sig"/>
  <line x1="320" y1="255" x2="450" y2="250" class="wire sig"/>
  <line x1="320" y1="295" x2="450" y2="285" class="wire sig"/>

  <!-- Wires Arduino -> Encoder -->
  <line x1="320" y1="335" x2="450" y2="515" class="wire sig"/>
  <line x1="320" y1="375" x2="450" y2="545" class="wire sig"/>
  <line x1="320" y1="435" x2="450" y2="575" class="wire pwr"/>
  <line x1="320" y1="475" x2="450" y2="605" class="wire gnd"/>

  <!-- Wires L298N -> Motor -->
  <line x1="730" y1="215" x2="830" y2="235" class="wire motor"/>
  <line x1="730" y1="250" x2="830" y2="270" class="wire motor"/>

  <!-- Power Supply -> L298N -->
  <line x1="820" y1="505" x2="730" y2="290" class="wire pwr"/>
  <line x1="820" y1="535" x2="730" y2="325" class="wire gnd"/>

  <!-- Common GND to Arduino -->
  <line x1="820" y1="535" x2="360" y2="480" class="wire gnd"/>

  <!-- Labels -->
  <text x="350" y="205" class="label">PWM</text>
  <text x="350" y="245" class="label">Control</text>
  <text x="350" y="285" class="label">Control</text>

  <text x="350" y="340" class="label">Feedback A</text>
  <text x="350" y="390" class="label">Feedback B</text>
  <text x="350" y="445" class="label">5V</text>
  <text x="350" y="490" class="label">GND</text>

  <text x="760" y="220" class="label">Motor Output</text>
  <text x="760" y="255" class="label">Motor Output</text>

  <text x="730" y="390" class="note">Important: Arduino GND, Encoder GND, and L298N GND must be connected together.</text>
  <text x="730" y="415" class="note">The motor is powered by the external 12V supply through the L298N.</text>
  <text x="730" y="440" class="note">Encoder VCC is supplied from Arduino 5V.</text>

  <!-- Legend -->
  <rect x="60" y="590" width="500" height="80" class="smallbox"/>
  <text x="85" y="625" class="label">Legend:</text>
  <line x1="170" y1="618" x2="230" y2="618" class="wire sig"/>
  <text x="240" y="625" class="label">Signal</text>
  <line x1="320" y1="618" x2="380" y2="618" class="wire pwr"/>
  <text x="390" y="625" class="label">Power</text>
  <line x1="170" y1="650" x2="230" y2="650" class="wire gnd"/>
  <text x="240" y="657" class="label">Ground</text>
  <line x1="320" y1="650" x2="380" y2="650" class="wire motor"/>
  <text x="390" y="657" class="label">Motor Wires</text>
</svg>
