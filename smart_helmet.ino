#define IR_SENSOR 2
#define MQ3_SENSOR A0
#define VIBRATION_SENSOR 3
#define RELAY 4
#define BUZZER 5

int alcoholThreshold = 400;  // adjust based on testing

void setup() {
  pinMode(IR_SENSOR, INPUT);
  pinMode(VIBRATION_SENSOR, INPUT);
  pinMode(RELAY, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RELAY, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.begin(9600);
}

void loop() {
  int helmet = digitalRead(IR_SENSOR);
  int vibration = digitalRead(VIBRATION_SENSOR);
  int alcoholValue = analogRead(MQ3_SENSOR);

  Serial.print("Alcohol: ");
  Serial.println(alcoholValue);

  // Helmet + Alcohol condition
  if (helmet == HIGH && alcoholValue < alcoholThreshold) {
    digitalWrite(RELAY, HIGH);  // Allow engine start
    digitalWrite(BUZZER, LOW);
  } else {
    digitalWrite(RELAY, LOW);   // Block engine
    digitalWrite(BUZZER, HIGH);
  }

  // Accident detection
  if (vibration == HIGH) {
    Serial.println("Accident Detected!");
    digitalWrite(BUZZER, HIGH);
    delay(3000);
    digitalWrite(BUZZER, LOW);

    // GSM alert can be added here
  }

  delay(500);
}