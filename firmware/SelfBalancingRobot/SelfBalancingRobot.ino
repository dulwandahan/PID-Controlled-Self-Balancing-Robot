// ============================================================
// ESP32 TWO-WHEEL SELF-BALANCING ROBOT
// Automatic startup - NO HTML - NO WIFI
// MPU6050 Gyro Y | TB6612FNG
// ESP32 Arduino Core 3.x
// ============================================================

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// ---------------- MPU6050 ----------------

Adafruit_MPU6050 mpu;

#define SDA_PIN 21
#define SCL_PIN 22

// ---------------- TB6612FNG ----------------

// LEFT MOTOR - CHANNEL A
#define AIN1 32
#define AIN2 33
#define PWMA 14

// RIGHT MOTOR - CHANNEL B
#define BIN1 26
#define BIN2 27
#define PWMB 25

#define STBY 13
#define LED_PIN 2

// ---------------- PWM ----------------

const int PWM_FREQUENCY = 20000;
const int PWM_RESOLUTION = 8;

// ---------------- PID SETTINGS ----------------

// Starting values from your original code
float Kp = 8.0f;
float Ki = 0.0f;
float Kd = 0.3f;

float balanceAngle = 0.0f;

float error = 0.0f;
float previousError = 0.0f;
float integral = 0.0f;
float pidOutput = 0.0f;

// ---------------- GYRO Y ----------------

float gyroYOffset = 0.0f;

float rawGyroY = 0.0f;
float gyroY = 0.0f;

float angle = 0.0f;

float gyroScale = 0.50f;
float filteredGyroY = 0.0f;
float gyroFilterAlpha = 0.20f;

// ---------------- TIMING ----------------

unsigned long previousMicros = 0;

float loopDt = 0.005f;

const float MAX_ANGLE = 35.0f;

// ---------------- MOTOR SETTINGS ----------------

// Reverse this to -1 if motor correction is backwards.
int MOTOR_DIRECTION = 1;

int leftMotorPWM = 100;
int rightMotorPWM = 100;

int MIN_PWM = 0;

// ---------------- ROBOT STATE ----------------

bool balancing = false;
bool fallDetected = false;

// ---------------- LED STATE ----------------

enum LedState {
  LED_IDLE,
  LED_CALIBRATING,
  LED_BALANCING,
  LED_FALL
};

LedState ledState = LED_IDLE;

unsigned long lastLedMillis = 0;
bool ledValue = false;


// ============================================================
// MOTOR CONTROL
// ============================================================

void stopMotors() {

  ledcWrite(PWMA, 0);
  ledcWrite(PWMB, 0);

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);

  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
}


void setOneMotor(
  int command,
  int in1,
  int in2,
  int pwmPin,
  int pwmLimit
) {

  command = constrain(command, -255, 255);

  if (command > 0) {

    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);

  }
  else if (command < 0) {

    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);

  }
  else {

    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);

  }

  int pwm = abs(command);

  if (pwm > 0 && pwm < MIN_PWM) {
    pwm = MIN_PWM;
  }

  pwm = constrain(pwm, 0, 255);

  pwm = (pwm * constrain(pwmLimit, 0, 255)) / 255;

  ledcWrite(pwmPin, pwm);
}


void setMotors(int command) {

  if (!balancing) {

    stopMotors();
    return;

  }

  command = constrain(
    command * MOTOR_DIRECTION,
    -255,
    255
  );

  setOneMotor(
    command,
    AIN1,
    AIN2,
    PWMA,
    leftMotorPWM
  );

  setOneMotor(
    command,
    BIN1,
    BIN2,
    PWMB,
    rightMotorPWM
  );
}


// ============================================================
// GYROSCOPE CALIBRATION
// ============================================================

void calibrateGyroY() {

  balancing = false;

  stopMotors();

  ledState = LED_CALIBRATING;

  Serial.println();
  Serial.println("================================");
  Serial.println("GYROSCOPE Y CALIBRATION");
  Serial.println("Keep robot completely STILL!");
  Serial.println("================================");

  const int samples = 1000;

  float sumY = 0.0f;

  sensors_event_t a, g, temp;

  for (int i = 0; i < samples; i++) {

    mpu.getEvent(&a, &g, &temp);

    sumY += g.gyro.y;

    delay(2);

  }

  gyroYOffset = sumY / samples;

  angle = 0.0f;

  rawGyroY = 0.0f;
  gyroY = 0.0f;
  filteredGyroY = 0.0f;

  integral = 0.0f;
  previousError = 0.0f;
  pidOutput = 0.0f;

  fallDetected = false;

  previousMicros = micros();

  ledState = LED_IDLE;

  Serial.println("Gyroscope calibration completed.");

  Serial.print("Gyro Y offset: ");
  Serial.println(gyroYOffset * 180.0f / PI, 4);

}


// ============================================================
// READ MPU6050
// ============================================================

void readMPU() {

  sensors_event_t a, g, temp;

  mpu.getEvent(&a, &g, &temp);

  // Gyro output: rad/s -> degrees/s

  rawGyroY =
    (g.gyro.y - gyroYOffset) * 180.0f / PI;

  // Low-pass filter

  filteredGyroY +=
    gyroFilterAlpha * (rawGyroY - filteredGyroY);

  // Gyro scaling

  gyroY = filteredGyroY * gyroScale;

  // Calculate loop time

  unsigned long now = micros();

  loopDt = (now - previousMicros) / 1000000.0f;

  previousMicros = now;

  if (loopDt <= 0.0f || loopDt > 0.05f) {

    loopDt = 0.005f;

  }

  // Gyroscope-only angle integration

  angle += gyroY * loopDt;

}


// ============================================================
// PID CONTROLLER
// ============================================================

void calculatePID() {

  error = balanceAngle - angle;

  // Integral

  integral += error * loopDt;

  integral = constrain(
    integral,
    -100.0f,
    100.0f
  );

  // Derivative

  float derivative = 0.0f;

  if (loopDt > 0.0f) {

    derivative =
      (error - previousError) / loopDt;

  }

  // PID output

  pidOutput =
    Kp * error +
    Ki * integral +
    Kd * derivative;

  pidOutput = constrain(
    pidOutput,
    -255.0f,
    255.0f
  );

  previousError = error;

  setMotors((int)pidOutput);

}


// ============================================================
// AUTOMATIC STARTUP
// ============================================================

void automaticStart() {

  Serial.println();
  Serial.println("================================");
  Serial.println("ROBOT AUTOMATIC STARTUP");
  Serial.println("================================");

  balancing = false;

  stopMotors();

  // Countdown

  for (int i = 3; i > 0; i--) {

    Serial.print("Balancing starts in: ");
    Serial.println(i);

    digitalWrite(LED_PIN, HIGH);
    delay(200);

    digitalWrite(LED_PIN, LOW);
    delay(800);

  }

  // Reset controller variables

  angle = 0.0f;

  integral = 0.0f;
  previousError = 0.0f;
  pidOutput = 0.0f;

  filteredGyroY = 0.0f;

  fallDetected = false;

  previousMicros = micros();

  // START BALANCING

  balancing = true;

  ledState = LED_BALANCING;

  Serial.println();
  Serial.println("********************************");
  Serial.println("       BALANCING STARTED        ");
  Serial.println("********************************");

}


// ============================================================
// LED INDICATOR
// ============================================================

void updateLED() {

  unsigned long now = millis();

  if (ledState == LED_BALANCING) {

    digitalWrite(LED_PIN, HIGH);

  }
  else {

    unsigned long interval;

    if (ledState == LED_CALIBRATING) {

      interval = 150;

    }
    else if (ledState == LED_FALL) {

      interval = 100;

    }
    else {

      interval = 1000;

    }

    if (now - lastLedMillis >= interval) {

      lastLedMillis = now;

      ledValue = !ledValue;

      digitalWrite(LED_PIN, ledValue);

    }

  }

}


// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(115200);

  delay(500);

  Serial.println();
  Serial.println("ESP32 SELF BALANCING ROBOT");
  Serial.println("No HTML / No WiFi required.");

  // Motor pins

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY, OUTPUT);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(STBY, HIGH);

  digitalWrite(LED_PIN, LOW);

  stopMotors();

  // PWM initialization - ESP32 Core 3.x

  if (!ledcAttach(PWMA, PWM_FREQUENCY, PWM_RESOLUTION)) {

    Serial.println("LEFT PWM initialization FAILED!");

    while (true) {
      stopMotors();
      delay(100);
    }

  }

  if (!ledcAttach(PWMB, PWM_FREQUENCY, PWM_RESOLUTION)) {

    Serial.println("RIGHT PWM initialization FAILED!");

    while (true) {
      stopMotors();
      delay(100);
    }

  }

  stopMotors();

  // I2C initialization

  Wire.begin(SDA_PIN, SCL_PIN);

  Wire.setClock(400000);

  // MPU6050 initialization

  Serial.println("Initializing MPU6050...");

  if (!mpu.begin()) {

    Serial.println("MPU6050 NOT FOUND!");

    while (true) {

      stopMotors();

      digitalWrite(LED_PIN, !digitalRead(LED_PIN));

      delay(150);

    }

  }

  // Sensor configuration

  mpu.setAccelerometerRange(
    MPU6050_RANGE_8_G
  );

  mpu.setGyroRange(
    MPU6050_RANGE_500_DEG
  );

  mpu.setFilterBandwidth(
    MPU6050_BAND_21_HZ
  );

  Serial.println("MPU6050 initialized.");

  // Calibrate gyro

  calibrateGyroY();

  // Automatically start balancing

  automaticStart();

}


// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  // Read MPU6050 continuously

  readMPU();

  if (balancing) {

    // Fall detection

    if (fabs(angle) > MAX_ANGLE) {

      balancing = false;

      fallDetected = true;

      stopMotors();

      integral = 0.0f;
      previousError = 0.0f;
      pidOutput = 0.0f;

      ledState = LED_FALL;

      Serial.println();
      Serial.println("********************************");
      Serial.println("       FALL DETECTED!");
      Serial.println("       MOTORS STOPPED!");
      Serial.println("********************************");

    }
    else {

      // Execute PID controller

      calculatePID();

    }

  }
  else {

    stopMotors();

  }

  // LED status

  updateLED();

  // Small loop delay

  delay(1);

}
