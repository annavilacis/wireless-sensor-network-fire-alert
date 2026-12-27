#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_NeoPixel.h>

#define DHTPIN 7
#define DHTTYPE DHT22

#define LED_PIN 6
#define NUM_LEDS 64   

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_NeoPixel matrix(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

const int gasPin = A0;

void setMatrixColor(uint32_t color) {
  for (int i = 0; i < NUM_LEDS; i++) {
    matrix.setPixelColor(i, color);
  }
  matrix.show();
}

void setup() {
  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  matrix.begin();
  matrix.setBrightness(40);
  matrix.show();

  lcd.setCursor(0, 0);
  lcd.print("DHT22 + Gas");
  lcd.setCursor(0, 1);
  lcd.print("NeoPixel OK");
  delay(2000);
  lcd.clear();
}

void loop() {
  delay(2500);

  float temperatura = dht.readTemperature();
  float humedad = dht.readHumidity();

  int gasRaw = analogRead(gasPin);
  int gasPercent = map(gasRaw, 0, 1023, 0, 100);

  String estadoGas;

  if (gasPercent < 30) {
    estadoGas = "BAJO";
    setMatrixColor(matrix.Color(0, 255, 0));     
  } 
  else if (gasPercent < 70) {
    estadoGas = "MEDIO";
    setMatrixColor(matrix.Color(255, 120, 0));    
  } 
  else {
    estadoGas = "ALTO";
    setMatrixColor(matrix.Color(255, 0, 0));      
  }

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" C | Humedad: ");
  Serial.print(humedad);
  Serial.print(" % | Gas raw: ");
  Serial.print(gasRaw);
  Serial.print(" | Gas: ");
  Serial.print(gasPercent);
  Serial.print(" % | Estado: ");
  Serial.println(estadoGas);

  lcd.clear();

  if (isnan(temperatura) || isnan(humedad)) {
    lcd.setCursor(0, 0);
    lcd.print("Error DHT22");
    lcd.setCursor(0, 1);
    lcd.print("Gas:");
    lcd.print(gasPercent);
    lcd.print("% ");
    lcd.print(estadoGas);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperatura, 1);
  lcd.print("C H:");
  lcd.print(humedad, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Gas:");
  lcd.print(gasPercent);
  lcd.print("% ");
  lcd.print(estadoGas);
}