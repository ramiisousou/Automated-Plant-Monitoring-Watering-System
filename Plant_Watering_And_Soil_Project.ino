#include <LiquidCrystal.h>
#include <DHT.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define PHOTO_PIN A0
#define SOIL_PIN A1
#define BUTTON_PIN 13
#define PUMP_PIN 8

bool useFahrenheit = false;
bool pumpOn = false;

int soilDryThreshold = 600;    // All three values can be changed depending on desired condition for pla
int soilWetThreshold = 400;    
int lightLowThreshold = 200;   

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  lcd.begin(16, 2);
  dht.begin();
  lcd.print("Plant Monitor");
  delay(1500);
  lcd.clear();
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) { // If button is pressed
    useFahrenheit = !useFahrenheit; // For future reference to see whether to display temp in C or F
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Changing Units...");
    delay(500);
    while (digitalRead(BUTTON_PIN) == LOW);  // Wait for button release
    lcd.clear();
  }

  float tempC = dht.readTemperature();
  float tempF = dht.readTemperature(true);
  float hum = dht.readHumidity();
  int lightLevel = analogRead(PHOTO_PIN);
  int soilValue = analogRead(SOIL_PIN);

  // Control pump based on soil moisture and light
  if ((soilValue > soilDryThreshold && lightLevel < lightLowThreshold) && !pumpOn) { // Requirements to initiate watering
    pumpOn = true;
    digitalWrite(PUMP_PIN, HIGH);
  } 
  else if ((soilValue < soilWetThreshold && lightLevel >= lightLowThreshold) && pumpOn) { // Requirements to stop
    pumpOn = false;
    digitalWrite(PUMP_PIN, LOW);
  }

  lcd.setCursor(0, 0); // Display temperature and humidity on first line
  lcd.print("T:");
  if (isnan(tempC)) {
    lcd.print("--");
  } else {
    if (useFahrenheit) {
      lcd.print(tempF, 1);
      lcd.print((char)223);
      lcd.print("F ");
    } else {
      lcd.print(tempC, 1);
      lcd.print((char)223);
      lcd.print("C ");
    }
  }

  lcd.print("H:");
  if (isnan(hum)) {
    lcd.print("--");
  } else {
    lcd.print(hum, 0);
  }
  lcd.print("%");

  lcd.setCursor(0, 1);
  if (pumpOn) {
    lcd.print("Watering Now    "); 
  } else {
    lcd.print("L:");
    lcd.print(lightLevel);
    lcd.print(" S:");
    lcd.print(soilValue);
    lcd.print("  ");
  }

  delay(2000);
}
