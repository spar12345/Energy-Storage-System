const int solarPin = A1;     // Voltage from solar panel
const int batteryPin = A0;   // Voltage from battery
const int chargeControlPin = 8;
const int loadControlPin = 9;

float solarVoltage = 0.0;
float batteryVoltage = 0.0;

void setup() {
  pinMode(chargeControlPin, OUTPUT);
  pinMode(loadControlPin, OUTPUT);
  digitalWrite(chargeControlPin, LOW);
  digitalWrite(loadControlPin, LOW);

  Serial.begin(9600);
}

void loop() {
  // Read analog values
  int solarRaw = analogRead(solarPin);
  int batteryRaw = analogRead(batteryPin);

  // Convert to voltage (assuming voltage divider and 5V ref)
  solarVoltage = (solarRaw * 5.0 / 1023.0) * 2;
  batteryVoltage = (batteryRaw * 5.0 / 1023.0) * 2;

  Serial.print("Solar: ");
  Serial.print(solarVoltage);
  Serial.print(" V | Battery: ");
  Serial.print(batteryVoltage);
  Serial.println(" V");

  // Charging logic
  if (solarVoltage > 5.0 && batteryVoltage < 4.1) {
    digitalWrite(chargeControlPin, HIGH); // Start charging
  } else {
    digitalWrite(chargeControlPin, LOW);  // Stop charging
  }

  // Load control
  if (batteryVoltage > 3.3) {
    digitalWrite(loadControlPin, HIGH); // Allow power to load
  } else {
    digitalWrite(loadControlPin, LOW);  // Cut load to protect battery
  }

  delay(1000);
}

