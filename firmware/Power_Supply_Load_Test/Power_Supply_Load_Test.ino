
const int LOAD_PIN = D5;
const int ADC_PIN = A0;
const int NUM_SAMPLES = 50;

// ADC calibration constants
const float ADC_OFFSET = 8.01;
const float VOLTS_PER_COUNT = 0.041828;

// Load switching parameters
const unsigned long SWITCH_INTERVAL = 10000;
unsigned long lastSwitch = 0;

bool loadState = false;

float readAverageADC() {
  unsigned long sum = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    sum += analogRead(ADC_PIN);
    delay(2);
  }

  return (float)sum / NUM_SAMPLES;
}

float calculateVoltage(float adc) {
  float voltage = (adc - ADC_OFFSET) * VOLTS_PER_COUNT;

  return max(0.0f, voltage);
}

void setup() {
  digitalWrite(LOAD_PIN, LOW);
  pinMode(LOAD_PIN, OUTPUT);

  Serial.begin(115200);
  delay(1000);

  Serial.println("==========================");
  Serial.println("Controlled Load Test - P05");
  Serial.println("==========================");
  Serial.println("Time(ms),Load,ADC,Voltage(V)");

  lastSwitch = millis();
}

void loop() {
  if (millis() - lastSwitch >= SWITCH_INTERVAL) {
    lastSwitch = millis();

    loadState = !loadState;

    digitalWrite(LOAD_PIN, loadState ? HIGH : LOW);

    Serial.print("LOAD SWITCHED: ");
    Serial.println(loadState ? "ON" : "OFF");
  }

  float adc = readAverageADC();
  float voltage = calculateVoltage(adc);

  Serial.print(millis());
  Serial.print(",");

  Serial.print(loadState ? "ON" : "OFF");
  Serial.print(",");

  Serial.print(adc, 2);
  Serial.print(",");

  Serial.println(voltage, 3);

  delay(250);
}
