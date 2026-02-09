#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SENSOR_1_PIN 2 // IR sensor 1
#define SENSOR_2_PIN 3 // IR sensor 2

volatile unsigned long timeSensor1 = 0;
volatile unsigned long timeSensor2 = 0;
volatile bool sensor1Triggered = false;
volatile bool sensor2Triggered = false;

const float distanceBetweenSensors = 0.1; // meters
float speed = 0; // m/s

unsigned long lastDetectionTime = 0; // millis of last object detection
const unsigned long resetDelay = 3000; // 3 seconds in milliseconds

// Forward declarations for ISR functions
void sensor1ISR();
void sensor2ISR();

void setup() {
  lcd.begin(16, 2);  
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Speed Detector");
  delay(2000);  // Show title
  lcd.clear();   // Clear LCD after title

  pinMode(SENSOR_1_PIN, INPUT);
  pinMode(SENSOR_2_PIN, INPUT);

  // Attach interrupts for sensors
  attachInterrupt(digitalPinToInterrupt(SENSOR_1_PIN), sensor1ISR, RISING);
  attachInterrupt(digitalPinToInterrupt(SENSOR_2_PIN), sensor2ISR, RISING);
}

void loop() {
  // If both sensors triggered → calculate speed
  if (sensor1Triggered && sensor2Triggered) {
    sensor1Triggered = false;
    sensor2Triggered = false;

    unsigned long timeDifference = abs(timeSensor2 - timeSensor1); // microseconds

    if (timeDifference > 0) {  // valid reading
      speed = distanceBetweenSensors / (timeDifference / 1000000.0); // m/s
      lastDetectionTime = millis(); // update last detection time
    }
  }

  // If 5 seconds passed since last detection → reset speed to 0
  if (millis() - lastDetectionTime > resetDelay) {
    speed = 0;
  }

  // Display speed
  lcd.setCursor(0, 0);
  lcd.print("Speed: ");
  lcd.print(speed, 2);
  lcd.print(" m/s  "); // extra spaces to clear old digits

  // Display category only if speed > 0
  lcd.setCursor(0, 1);
  if (speed > 0 && speed < 50) {
    lcd.print("LOW SPEED      ");
  } else if (speed >= 50 && speed < 80) {
    lcd.print("NORMAL SPEED   ");
  } else if (speed >= 80) {
    lcd.print("HIGH SPEED     ");
  } else {
    lcd.print("                "); // speed = 0 → blank category
  }

  delay(200); // small delay for LCD update
}

// Interrupt Service Routines
void sensor1ISR() {
  if (!sensor1Triggered) {
    timeSensor1 = micros();
    sensor1Triggered = true;
  }
}

void sensor2ISR() {
  if (!sensor2Triggered) {
    timeSensor2 = micros();
    sensor2Triggered = true;
  }
}
