
const int ADC_PIN = A0;
const int NUM_SAMPLES = 50;

// Empirical ADC calibration
const float ADC_OFFSET = 8.01;
const float VOLTS_PER_COUNT = 0.041828;

// Fault thresholds
const float POWER_LOSS_LIMIT = 1.00;
const float UNDERVOLTAGE_LIMIT = 4.75;
const float OVERVOLTAGE_LIMIT = 5.25;

enum PowerState {
  POWER_LOSS,
  UNDERVOLTAGE,
  NORMAL,
  OVERVOLTAGE
};

PowerState previousState = NORMAL;

unsigned long faultCount = 0;
unsigned long sampleCount = 0;

float readAverageADC() {
  unsigned long sum = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    sum += analogRead(ADC_PIN);
    delay(2);
  }

  return (float)sum / NUM_SAMPLES;
}

float calculateVoltage(float adc) {
  float voltage =
      (adc - ADC_OFFSET) * VOLTS_PER_COUNT;

  return max(0.0f, voltage);
}

PowerState classifyVoltage(float voltage) {
  if (voltage < POWER_LOSS_LIMIT)
    return POWER_LOSS;

  if (voltage < UNDERVOLTAGE_LIMIT)
    return UNDERVOLTAGE;

  if (voltage > OVERVOLTAGE_LIMIT)
    return OVERVOLTAGE;

  return NORMAL;
}

const char* stateName(PowerState state) {
  switch (state) {
    case POWER_LOSS:
      return "POWER LOSS";

    case UNDERVOLTAGE:
      return "UNDERVOLTAGE";

    case NORMAL:
      return "NORMAL";

    case OVERVOLTAGE:
      return "OVERVOLTAGE";

    default:
      return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("==========================");
  Serial.println("Power Supply Fault Monitor");
  Serial.println("==========================");

  Serial.println(
    "Time(ms),ADC,Voltage(V),Status,Faults"
  );
}

void loop() {
  float adc = readAverageADC();
  float voltage = calculateVoltage(adc);

  PowerState currentState =
      classifyVoltage(voltage);

  sampleCount++;

  if (currentState != previousState) {

    if (currentState != NORMAL) {
      faultCount++;

      Serial.print("FAULT EVENT: ");
      Serial.println(stateName(currentState));

    } else {
      Serial.println("RECOVERY: NORMAL");
    }

    previousState = currentState;
  }

  Serial.print(millis());
  Serial.print(",");

  Serial.print(adc, 2);
  Serial.print(",");

  Serial.print(voltage, 3);
  Serial.print(",");

  Serial.print(stateName(currentState));
  Serial.print(",");

  Serial.println(faultCount);

  delay(250);
}
