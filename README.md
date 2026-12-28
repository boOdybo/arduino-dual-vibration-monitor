# Arduino Dual Vibration Monitor

Educational dual-accelerometer vibration comparison prototype. Two MPU6050 sensors accessed via an I2C multiplexer at 0x70, baseline calibration, adaptive drift handling, filtered peak/RMS-like index and 20x4 I2C LCD. The index is an illustrative firmware-specific value, not a calibrated earthquake magnitude, structural safety measurement, or emergency alert. Requires Wire, LiquidCrystal_I2C and a compatible MPU6050 library. Arduino Uno is the selected compilation target, not a verified physical deployment.

## Build
Open the sketch in Arduino IDE: `SeismicMonitor_DualBuilding/SeismicMonitor_DualBuilding.ino`. Board target: `arduino:avr:uno`. Change any demo AP password before device use. No physical device was flashed or tested in this preparation pass. No personal data, private configuration, measurements or assets included.

## Build verification
PASS. Arduino Uno compilation target. Flash 12,640 bytes (39%); static RAM 676 bytes (33%). No hardware test or calibration was performed.
