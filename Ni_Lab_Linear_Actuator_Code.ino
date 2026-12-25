#include <Arduino.h>
#include <LiquidCrystal.h>
#include <math.h>

// =====================================================
// POTENTIOMETERS
// =====================================================

const int PIN_FREQ_POT = 33;
const int PIN_AMP_POT  = 25;

// =====================================================
// LCD
// =====================================================

const int RS = 15;
const int E  = 13;
const int D4 = 23;
const int D5 = 16;
const int D6 = 17;
const int D7 = 4;

LiquidCrystal lcd(RS, E, D4, D5, D6, D7);

// =====================================================
// L298N
// =====================================================

const int PIN_IN1 = 19;
const int PIN_IN2 = 5;
const int PIN_ENA = 21;

// =====================================================
// PWM
// =====================================================

// Above audible range
const int PWM_FREQ_HZ = 20000;
const int PWM_RES_BITS = 8;

// Allow full electrical command
const int MAX_PWM_LIMIT = 255;

// =====================================================
// FREQUENCY RANGE
// =====================================================

const float MIN_FREQ_HZ = 0.10;
const float MAX_FREQ_HZ = 10.0;

// =====================================================
// ADC AVERAGING
// =====================================================

const int NUM_SAMPLES = 32;

// =====================================================
// MOTION STATE
// =====================================================

float phase = 0.0;
unsigned long previousMicros = 0;

// =====================================================
// LCD UPDATE
// =====================================================

unsigned long lastDisplayUpdate = 0;
const unsigned long DISPLAY_INTERVAL_MS = 120;

// =====================================================
// AVERAGED ADC
// =====================================================

int readAverageADC(int pin) {

  long sum = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }

  return sum / NUM_SAMPLES;
}

// =====================================================

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  // LCD
  lcd.begin(16, 2);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Needle Actuator");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  // L298N
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);

  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);

  ledcAttach(PIN_ENA, PWM_FREQ_HZ, PWM_RES_BITS);
  ledcWrite(PIN_ENA, 0);

  delay(1500);

  lcd.clear();

  previousMicros = micros();
}

// =====================================================

void loop() {

  // --------------------------------------------------
  // READ KNOBS
  // --------------------------------------------------

  int freqRaw = readAverageADC(PIN_FREQ_POT);
  int ampRaw  = readAverageADC(PIN_AMP_POT);

  // --------------------------------------------------
  // FREQUENCY
  // --------------------------------------------------

  float frequency =
      MIN_FREQ_HZ +
      ((float)freqRaw / 4095.0) *
      (MAX_FREQ_HZ - MIN_FREQ_HZ);

  // --------------------------------------------------
  // AMPLITUDE
  // --------------------------------------------------

  float amplitudeFraction =
      (float)ampRaw / 4095.0;

  // Small dead zone so "zero" is actually zero
  if (amplitudeFraction < 0.02) {
    amplitudeFraction = 0.0;
  }

  int maxPWM =
      (int)(amplitudeFraction * MAX_PWM_LIMIT);

  // --------------------------------------------------
  // TIME STEP
  // --------------------------------------------------

  unsigned long currentMicros = micros();

  float dt =
      (currentMicros - previousMicros)
      / 1000000.0;

  previousMicros = currentMicros;

  // --------------------------------------------------
  // UPDATE OSCILLATION PHASE
  // --------------------------------------------------

  phase +=
      2.0 * PI * frequency * dt;

  while (phase >= 2.0 * PI) {
    phase -= 2.0 * PI;
  }

  // --------------------------------------------------
  // SINE-WAVE MOTION COMMAND
  // --------------------------------------------------

  float command = sin(phase);

  int pwmValue =
      (int)(fabs(command) * maxPWM);

  // --------------------------------------------------
  // DIRECTION
  // --------------------------------------------------

  if (command > 0.0) {

    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);

  }
  else if (command < 0.0) {

    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, HIGH);

  }
  else {

    pwmValue = 0;
  }

  // --------------------------------------------------
  // DRIVE SPEAKER
  // --------------------------------------------------

  ledcWrite(PIN_ENA, pwmValue);

  // --------------------------------------------------
  // LCD + SERIAL
  // --------------------------------------------------

  if (millis() - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {

    lastDisplayUpdate = millis();

    int amplitudePercent =
        (int)(amplitudeFraction * 100.0);

    // Line 1
    lcd.setCursor(0, 0);

    lcd.print("Freq:");

    if (frequency < 10.0) {
      lcd.print(frequency, 2);
    }
    else {
      lcd.print(frequency, 1);
    }

    lcd.print("Hz   ");

    // Line 2
    lcd.setCursor(0, 1);

    lcd.print("Amp :");
    lcd.print(amplitudePercent);
    lcd.print("%     ");

    // Serial monitor
    Serial.print("Frequency: ");
    Serial.print(frequency, 2);

    Serial.print(" Hz   Amplitude: ");
    Serial.print(amplitudePercent);

    Serial.print("%   PWM: ");
    Serial.println(pwmValue);
  }

  delay(1);
}