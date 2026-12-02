
const int ADC_PIN = A0;
const int NUM_SAMPLES = 100;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Power Supply Monitoring");
  Serial.println("ADC Calibration Test");
}

void loop() {
  unsigned long sum = 0;
  int minADC = 1023;
  int maxADC = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    int reading = analogRead(ADC_PIN);

    sum += reading;

    if (reading < minADC)
      minADC = reading;

    if (reading > maxADC)
      maxADC = reading;

    delay(5);
  }

  float averageADC = (float)sum / NUM_SAMPLES;

  Serial.print("ADC Average: ");
  Serial.print(averageADC, 2);

  Serial.print(" | Min: ");
  Serial.print(minADC);

  Serial.print(" | Max: ");
  Serial.print(maxADC);

  Serial.print(" | Noise (counts): ");
  Serial.println(maxADC - minADC);

  delay(1000);
}
