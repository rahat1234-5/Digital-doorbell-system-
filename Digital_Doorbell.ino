const int buttonPin =2 ;   // Push button (active LOW with INPUT_PULLUP) [0.7.1]
const int ledPin =8 ;      // Indicator LED [0.7.1]
const int buzzerPin = 9;   // Passive buzzer / piezo speaker [0.7.1, 0.7.11]

const unsigned long debounceDelay = 50;
const unsigned long cooldownMs = 1500;

int lastReading = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long lastRingTime = 0;
int ringCount = 0;

void playDingDong() {
  digitalWrite(ledPin, HIGH);

  
  tone(buzzerPin, 720,980); // E5
  delay(280);

 
  tone(buzzerPin, 788, 988); // C5
  delay(480);

  noTone(buzzerPin);
  digitalWrite(ledPin, LOW);
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // [0.7.1]
  pinMode(ledPin, OUTPUT);          // [0.7.1]
  pinMode(buzzerPin, OUTPUT);       // [0.7.1]

  Serial.begin(115200);             // [0.7.1]
  Serial.println("Simulated Digital Doorbell Ready.");
}

void loop() {
  int reading = digitalRead(buttonPin);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      unsigned long now = millis();
      if (buttonState == LOW && (now - lastRingTime) >= cooldownMs) {
        ringCount++;
        lastRingTime = now;

        Serial.print("Doorbell #");
        Serial.print(ringCount);
        Serial.println(" rung! Visitor at the door.");

        playDingDong();
      }
    }
  }

  lastReading = reading;
}
