#include <LiquidCrystal_I2C.h>


const int TRIG_PIN = 14;
const int ECHO_PIN = 12;

const int SCL_PIN = 5;
const int SDA_PIN = 4;

const int LED_PIN = 13;

#define SOUND_SPEED 0.034 // in cm/µs

long duration;
float distance;
float brightness;

LiquidCrystal_I2C lcd(0x27, 16, 2); // configure display

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.init();
  lcd.backlight();

  Serial.println("setup");
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  distance = duration * SOUND_SPEED * 0.5;

  Serial.println("Distance: " + String(distance) + "cm");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(String(distance) + "cm");

  brightness = distance - 5;
  if(brightness > 20) {
    brightness = 255;
  }
  else {
    brightness = brightness * 0.05 * 255;
  }

  analogWrite(LED_PIN, brightness);

  delay(100);
}
