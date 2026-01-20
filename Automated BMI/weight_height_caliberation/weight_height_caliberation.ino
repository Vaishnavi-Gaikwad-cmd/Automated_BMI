#include <HX711_ADC.h>

// -------- PINS --------
#define HX_DOUT 4
#define HX_SCK  5

#define TRIG_PIN 6
#define ECHO_PIN 7

// -------- CONSTANTS --------
#define SENSOR_HEIGHT 183.0     // cm (6 feet)
#define CALIBRATION_FACTOR 696.0  // <-- change this

// -------- OBJECT --------
HX711_ADC LoadCell(HX_DOUT, HX_SCK);

// -------- VARIABLES --------
float weight = 0;
float height_cm = 0;

// -------- HEIGHT FUNCTION --------
float measureHeight() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) return -1;

  float distance = duration * 0.034 / 2;
  float height = SENSOR_HEIGHT - distance;

  // Optional: remove limits if you want to measure any height
  // if (height < 50 || height > 220) return -1;

  return height;
}

// -------- SETUP --------
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  LoadCell.begin();
  LoadCell.start(2000, true);   // tare at startup
  LoadCell.setCalFactor(CALIBRATION_FACTOR);

  Serial.println("Height & Weight Test Started");
  Serial.println("Stand on load cell...");
}

// -------- LOOP --------
void loop() {
  if (LoadCell.update()) {
    weight = LoadCell.getData();

    // Start measuring from 50 grams (0.05 kg)
    if (!isnan(weight) && weight > 0.05) {
      height_cm = measureHeight();

      if (height_cm > 0) {
        Serial.print("Weight: ");
        Serial.print(weight, 2);
        Serial.print(" kg | ");

        Serial.print("Height: ");
        Serial.print(height_cm, 1);
        Serial.println(" cm");
      }
    }
  }

  delay(100);
}
