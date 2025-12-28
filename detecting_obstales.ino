#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

#define ENA 3
#define ENB 11
#define IN1 A4
#define IN2 A3
#define IN3 A2
#define IN4 A1

#define LEFT_ENCODER 2
#define RIGHT_ENCODER 12

#define TRIG_PIN 13
#define ECHO_PIN A5

#define BUTTON_PIN A0

#define WHEEL_DIAMETER_CM 6.6
#define PULSES_PER_REV 20

volatile unsigned long leftCount = 0;
unsigned long rightCount = 0;

float distanceCM = 0.0;
bool running = false;
bool lastButtonState = false;

unsigned long lastLCDUpdate = 0;
unsigned long lastEncoderTime = 0;
unsigned long lastLeftCount = 0;
unsigned long lastRightCount = 0;

float lastSpeedKMH = 0.0;

void leftEncoderISR() { leftCount++; }

void readRightEncoder() {
  static int lastState = LOW;
  int currentState = digitalRead(RIGHT_ENCODER);
  if (currentState == HIGH && lastState == LOW) rightCount++;
  lastState = currentState;
}

float getDistanceCM() {
  static float lastDist = 0;
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 20000);
  if (duration == 0) return lastDist;

  float dist = duration * 0.034 / 2;
  lastDist = (0.3 * lastDist) + (0.7 * dist);
  return lastDist;
}

float calculateSpeedKMH() {
  unsigned long now = millis();
  unsigned long dt = now - lastEncoderTime;
  if (dt < 120) return lastSpeedKMH;

  unsigned long leftDiff = leftCount - lastLeftCount;
  unsigned long rightDiff = rightCount - lastRightCount;
  float avgPulses = (leftDiff + rightDiff) / 2.0;

  float circumferenceM = (WHEEL_DIAMETER_CM * 3.14159265) / 100.0;
  float revs = avgPulses / PULSES_PER_REV;
  float distM = revs * circumferenceM;

  float speedMS = distM / (dt / 1000.0);
  float speedKMH = speedMS * 3.6;

  lastLeftCount = leftCount;
  lastRightCount = rightCount;
  lastEncoderTime = now;
  lastSpeedKMH = speedKMH;

  return speedKMH;
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void goForward(int L, int R) {
  analogWrite(ENA, L);
  analogWrite(ENB, R);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward(int L, int R) {
  analogWrite(ENA, L);
  analogWrite(ENB, R);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft(int spd) {
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight(int spd) {
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

bool selectPressed() {
  int value = analogRead(BUTTON_PIN);
  return (value > 600 && value < 800);
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();

  pinMode(LEFT_ENCODER, INPUT); pinMode(RIGHT_ENCODER, INPUT);
  attachInterrupt(digitalPinToInterrupt(LEFT_ENCODER), leftEncoderISR, RISING);

  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);

  lcd.begin(16,2);
  lcd.print("Ready");
  lcd.setCursor(0,1);
  lcd.print("Press SELECT");

  delay(800);
  lastEncoderTime = millis();
}

void loop() {

  readRightEncoder();
  bool currentButton = selectPressed();

  // Toggle start/stop
  if (currentButton && !lastButtonState) {
    running = !running;
    lcd.clear();
    if (running) {
      lcd.print("Running...");
      leftCount = rightCount = 0;
      lastLeftCount = lastRightCount = 0;
      lastSpeedKMH = 0.0;
      lastEncoderTime = millis();
    } else {
      stopMotors();
      lcd.print("Stopped");
    }
    delay(300);
  }
  lastButtonState = currentButton;

  if (running) {
    distanceCM = getDistanceCM();
    float speedKMH = calculateSpeedKMH();

    if (distanceCM > 30) {
      goForward(200, 200);
    } 
    else if (distanceCM > 15 && distanceCM <= 30) {
      goForward(100, 100);
    } 
    else { 
      stopMotors();
      delay(100);
      moveBackward(150,150);
      delay(500);
      stopMotors();
      delay(200);

      turnLeft(140);
      delay(500);
      stopMotors();
      delay(200);

      if (getDistanceCM() <= 15) {
        turnRight(140);
        delay(700);
        stopMotors();
      }
    }

    if (millis() - lastLCDUpdate > 200) {
      lcd.setCursor(0,0);
      lcd.print("Dist:");
      lcd.print(distanceCM, 0);
      lcd.print("cm   ");

      lcd.setCursor(0,1);
      lcd.print("Spd:");
      lcd.print(speedKMH,2);
      lcd.print("km/h");
      lastLCDUpdate = millis();
    }
  }
}