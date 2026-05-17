const int TRIG_PIN = 14;
const int ECHO_PIN = 12;
const int LED_PIN = 5;

#define SOUND_SPEED 0.034 // cm/us

long duration;
float distance;
float brightness;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("setup");
}

void loop() {
  // CH_SR04
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);

  distance = duration * SOUND_SPEED * 0.5;

  Serial.println("Distance: " + String(distance) + "cm");

  brightness = distance - 5;
  if(brightness > 20) {
    brightness = 255;
  }
  else {
    brightness = brightness * 0.05 * 255;
  }

  analogWrite(LED_PIN, brightness);

  delay(200);
  
  //digitalWrite(LED_PIN, HIGH);
  //delay(1000);
  //digitalWrite(LED_PIN, LOW);
  //delay(1000);
}
