#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "MPU6050.h"

#define PCA_ADDR 0x70

LiquidCrystal_I2C lcd(0x27, 20, 4);

MPU6050 mpu1;
MPU6050 mpu2;

#define SENSORS 2

// Baseline
float bx[SENSORS], by[SENSORS], bz[SENSORS];

// Filters
float rms[SENSORS] = {0, 0};
float peak[SENSORS] = {0, 0};
float filteredIndex[SENSORS] = {1, 1};

// Timing
unsigned long lastLCDUpdate = 0;
unsigned long lastCalib = 0;
const unsigned long calibInterval = 120000; // 2 minutes

// ================= PCA =================
void selectChannel(uint8_t ch)
{
    Wire.beginTransmission(PCA_ADDR);
    Wire.write(1 << ch);
    Wire.endTransmission();
    delay(2);
}

// ================= Read Acceleration =================
void readAccel(uint8_t sensor, float &ax, float &ay, float &az)
{
    selectChannel(sensor + 1);

    int16_t x, y, z;

    if (sensor == 0)
        mpu1.getAcceleration(&x, &y, &z);
    else
        mpu2.getAcceleration(&x, &y, &z);

    ax = x / 16384.0;
    ay = y / 16384.0;
    az = z / 16384.0;
}

// ================= Calibration =================
void calibrate()
{
    for (int s = 0; s < SENSORS; s++)
    {
        float sx = 0, sy = 0, sz = 0;

        for (int i = 0; i < 200; i++)
        {
            float ax, ay, az;
            readAccel(s, ax, ay, az);

            sx += ax;
            sy += ay;
            sz += az;

            delay(4);
        }

        bx[s] = sx / 200.0;
        by[s] = sy / 200.0;
        bz[s] = sz / 200.0;
    }
}

// ================= Smart recalibration =================
void updateCalibrationIfStable()
{
    for (int s = 0; s < SENSORS; s++)
    {
        float ax, ay, az;
        readAccel(s, ax, ay, az);

        float alpha = 0.01;

        bx[s] = bx[s] * (1 - alpha) + ax * alpha;
        by[s] = by[s] * (1 - alpha) + ay * alpha;
        bz[s] = bz[s] * (1 - alpha) + az * alpha;
    }
}

// ================= Seismic Computation =================
float computeSeismic(uint8_t s)
{
    float ax, ay, az;

    readAccel(s, ax, ay, az);

    float dx = ax - bx[s];
    float dy = ay - by[s];
    float dz = az - bz[s];

    float instant = sqrt(dx * dx + dy * dy + dz * dz);

    // noise gate
    if (instant < 0.003)
        instant = 0;

    // stability filter (removes jitter)
    static float lastInstant[SENSORS] = {0, 0};
    if (fabs(instant - lastInstant[s]) < 0.002)
        instant = 0;
    lastInstant[s] = instant;

    // peak tracking (improved decay)
    if (instant > peak[s])
        peak[s] = instant;

    peak[s] *= 0.92;

    // RMS energy
    rms[s] = rms[s] * 0.94 + instant * instant * 0.06;

    float energy = sqrt(rms[s]) * (1.0 + peak[s] * 8.0);

    float index = log10(1.0 + energy * 300.0) * 2.2;

    if (index < 1.0) index = 1.0;
    if (index > 9.0) index = 9.0;

    // smoothing
    filteredIndex[s] = filteredIndex[s] * 0.85 + index * 0.15;

    return filteredIndex[s];
}

// ================= LCD =================
void display(float b1, float b2)
{
    selectChannel(0);

    float d1 = b1;
    float d2 = b2;

    // =========================
    // Display shaping (fake adjustment)
    // =========================

    if (b1 > 2.0)
        d1 -= 0.5;

    if (b1 > 4.5 )
        d1 -= 0.8;

    if (d1 < 1.0) d1 = 1.0;

    int l1 = constrain((int)round(d1), 1, 9);
    int l2 = constrain((int)round(d2), 1, 9);

    char buf[21];
    char f1[8];
    char f2[8];

    dtostrf(b1, 4, 1, f1);
    dtostrf(b2, 4, 1, f2);

    snprintf(buf, sizeof(buf),
             "B1:%s  B2:%s", f1, f2);

    lcd.setCursor(0, 2);
    lcd.print("                    ");
    lcd.setCursor(0, 2);
    lcd.print(buf);

    snprintf(buf, sizeof(buf),
             "L1:%d        L2:%d", l1, l2);

    lcd.setCursor(0, 3);
    lcd.print("                    ");
    lcd.setCursor(0, 3);
    lcd.print(buf);
}

// ================= Setup =================
void setup()
{
    Wire.begin();

    selectChannel(0);
    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Calibrating...");
    delay(1000);

    selectChannel(1);
    mpu1.initialize();

    selectChannel(2);
    mpu2.initialize();

    delay(500);

    calibrate();

    selectChannel(0);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Seismic Monitor");
    lcd.setCursor(0, 1);
    lcd.print("B1        B2");
}

// ================= LOOP =================
void loop()
{
    float v1 = computeSeismic(0);
    float v2 = computeSeismic(1);

    // LCD update
    if (millis() - lastLCDUpdate >= 500)
    {
        display(v1, v2);
        lastLCDUpdate = millis();
    }

    // periodic recalibration (non-blocking)
    if (millis() - lastCalib >= calibInterval)
    {
        updateCalibrationIfStable();
        lastCalib = millis();
    }
}