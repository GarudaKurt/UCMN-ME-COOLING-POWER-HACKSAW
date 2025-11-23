#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
#define PUMP_PIN 9 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

const unsigned char tempCold [] PROGMEM = {
  0b00001111,0b11110000,0b00011111,0b11111000,0b00111000,0b00011100,0b01110000,0b00001110,
  0b01110000,0b00001110,0b01110000,0b00001110,0b00111000,0b00011100,0b00011111,0b11111000
};
const unsigned char tempHot [] PROGMEM = {
  0b11111111,0b11111111,0b11111111,0b11111111,0b11000000,0b00000011,0b10000000,0b00000001,
  0b10111111,0b11111101,0b10111111,0b11111101,0b10000000,0b00000001,0b11000000,0b00000011
};

unsigned long lastPumpTime = 0;
unsigned long pumpStartTime = 0;
bool pumpActive = false;

const unsigned long interval = 15000;
const unsigned long pumpDuration = 4000;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  if (!mlx.begin()) {
    Serial.println("Error connecting to MLX sensor. Check wiring.");
    while (1);
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    while (1);
  }

  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  float tempC = mlx.readObjectTempC();
  Serial.print("Object Temp: "); Serial.println(tempC);

  unsigned long currentMillis = millis();

  if (tempC > 45) {
    if (!pumpActive && (currentMillis - lastPumpTime >= interval)) {
      digitalWrite(PUMP_PIN, HIGH);
      pumpStartTime = currentMillis;
      pumpActive = true;
      lastPumpTime = currentMillis;
    }
  } else {
    digitalWrite(PUMP_PIN, LOW);
    pumpActive = false;
  }

  if (pumpActive && (currentMillis - pumpStartTime >= pumpDuration)) {
    digitalWrite(PUMP_PIN, LOW);
    pumpActive = false;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Temperature:");

  display.setTextSize(2);
  display.setCursor(0, 10);
  display.print(tempC, 1);
  display.print(" C");

  if (tempC > 45) {
    display.drawBitmap(100, 8, tempHot, 16, 16, SSD1306_WHITE);
  } else {
    display.drawBitmap(100, 8, tempCold, 16, 16, SSD1306_WHITE);
  }

  display.display();

  delay(200);
}
