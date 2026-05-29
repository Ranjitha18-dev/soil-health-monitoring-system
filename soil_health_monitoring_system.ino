// Pin Definitions
#define MOISTURE_PIN A0
#define TEMP_PIN A1
#define BUTTON_PIN 2

#define RED_LED 5
#define GREEN_LED 6
#define BLUE_LED 7

// Calibration Values (CHANGE after testing)
#define DRY_SOIL 800
#define WET_SOIL 300

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.begin(9600);
  allOff();
}

void loop() {

  // Button Press Detection
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50); // debounce

    if (digitalRead(BUTTON_PIN) == LOW) {

      // Read Sensors
      int moistureValue = analogRead(MOISTURE_PIN);
      int tempValue = analogRead(TEMP_PIN);

      // Convert Temperature (LM35)
      float voltage = tempValue * (5.0 / 1023.0);
      float temperature = voltage * 100.0;

      // Normalize Moisture %
      int moisturePercent = map(moistureValue, DRY_SOIL, WET_SOIL, 0, 100);
      moisturePercent = constrain(moisturePercent, 0, 100);

      // Print Values
      Serial.println("------ SENSOR DATA ------");

      Serial.print("Moisture Raw: ");
      Serial.println(moistureValue);

      Serial.print("Moisture %: ");
      Serial.println(moisturePercent);

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      allOff();

      // Decision Logic
      if (moisturePercent >= 60) {
        digitalWrite(GREEN_LED, HIGH);
        Serial.println("Soil Status: FERTILE");
      }
      else if (moisturePercent >= 30) {
        digitalWrite(BLUE_LED, HIGH);
        Serial.println("Soil Status: MEDIUM");
      }
      else {
        digitalWrite(RED_LED, HIGH);
        Serial.println("Soil Status: INFERTILE");
      }

      // Wait until button released
      while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10);
      }

      delay(2000);
      allOff();
    }
  }
}

// Turn OFF all LEDs
void allOff() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
}