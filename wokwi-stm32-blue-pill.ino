
#define LED_PIN PC13

#define VOLTAGE_PIN PA0
#define CURRENT_PIN PA1
#define TEMPERATURE_PIN PA2

float batteryVoltage;
float batteryCurrent;
float batteryTemperature;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);

  analogReadResolution(10);

  Serial.println("Battery Management System");
  Serial.println("-------------------------");
}

void loop() {
  int voltageRaw = analogRead(VOLTAGE_PIN);
  int currentRaw = analogRead(CURRENT_PIN);
  int temperatureRaw = analogRead(TEMPERATURE_PIN);

  batteryVoltage = 8.0 + (voltageRaw / 1023.0) * 5.0;
  batteryCurrent = (currentRaw / 1023.0) * 8.0;
  batteryTemperature = 20.0 + (temperatureRaw / 1023.0) * 60.0;

  float stateOfCharge =
      (batteryVoltage - 9.0) / (12.6 - 9.0) * 100.0;

  stateOfCharge = constrain(stateOfCharge, 0, 100);

  bool overVoltage = batteryVoltage > 12.6;
  bool underVoltage = batteryVoltage < 9.0;
  bool overCurrent = batteryCurrent > 5.0;
  bool overTemperature = batteryTemperature > 60.0;

  bool alarm = overVoltage || underVoltage ||
               overCurrent || overTemperature;

  digitalWrite(LED_PIN, alarm ? LOW : HIGH);

  Serial.println("\n--- Battery Monitoring ---");

  Serial.print("Voltage: ");
  Serial.print(batteryVoltage, 2);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(batteryCurrent, 2);
  Serial.println(" A");

  Serial.print("Temperature: ");
  Serial.print(batteryTemperature, 2);
  Serial.println(" C");

  Serial.print("State of Charge: ");
  Serial.print(stateOfCharge, 2);
  Serial.println(" %");

  Serial.print("System Status: ");
  Serial.println(alarm ? "WARNING" : "NORMAL");

  delay(1000);
}
