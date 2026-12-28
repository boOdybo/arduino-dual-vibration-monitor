# Arduino Dual Vibration Monitor

![Technical overview: Dual Vibration Monitor](readme-assets/overview.svg)

**Two MPU6050 inputs · comparative LCD display**

Educational Arduino firmware for comparing vibration indices from two accelerometers. Demonstrates I2C channel selection, baseline calibration and a compact LCD presentation; not an earthquake detector or safety instrument.

## 01 · System flow

Two I2C accelerometers are selected through a multiplexer and compared using the firmware's derived index. No calibrated earthquake magnitude is calculated.

```mermaid
flowchart TD
    A["MPU6050 channel A"]:::input
    B["MPU6050 channel B"]:::input
    C["I2C multiplexer"]:::logic
    D["Baseline calibration / drift"]:::data
    E["Filtered peak and RMS-like index"]:::logic
    F["20x4 I2C LCD"]:::output
    G["Index is not a calibrated measurement"]:::guard
    A --> C
    B --> C
    C --> E
    D --> E
    E --> F
    E --> G
    classDef input fill:#123E43,stroke:#2DD4BF,color:#E6FFFB,stroke-width:2px
    classDef logic fill:#173C62,stroke:#60A5FA,color:#EFF6FF,stroke-width:2px
    classDef data fill:#553E20,stroke:#F59E0B,color:#FFF7DB,stroke-width:2px
    classDef output fill:#184A36,stroke:#4ADE80,color:#ECFDF5,stroke-width:2px
    classDef guard fill:#334155,stroke:#94A3B8,color:#F1F5F9,stroke-width:2px
```

**Color key:** Teal = input · Blue = processing · Amber = settings/storage · Green = output · Slate = constraints

**Source files**

- [`SeismicMonitor_DualBuilding/SeismicMonitor_DualBuilding.ino`](SeismicMonitor_DualBuilding/SeismicMonitor_DualBuilding.ino)

## 02 · What this project demonstrates

- Two accelerometer channels via an I2C multiplexer.
- Baseline calibration and adaptive drift handling.
- Filtered peak/RMS-like comparison calculation.
- 20x4 I2C LCD output.

## 03 · Scope and hardware requirements

Educational dual-accelerometer vibration comparison prototype. Two MPU6050 sensors accessed via an I2C multiplexer at 0x70, baseline calibration, adaptive drift handling, filtered peak/RMS-like index and 20x4 I2C LCD. The index is an illustrative firmware-specific value, not a calibrated earthquake magnitude, structural safety measurement, or emergency alert. Requires Wire, LiquidCrystal_I2C and a compatible MPU6050 library. Arduino Uno is the selected compilation target, not a verified physical deployment.

## 04 · Build
Open the sketch in Arduino IDE: `SeismicMonitor_DualBuilding/SeismicMonitor_DualBuilding.ino`. Board target: `arduino:avr:uno`. No physical device was flashed or tested in this preparation pass. No personal data, private configuration, measurements or assets included.

## 05 · Build verification
PASS. Arduino Uno compilation target. Flash 12,640 bytes (39%); static RAM 676 bytes (33%). No hardware test or calibration was performed.
