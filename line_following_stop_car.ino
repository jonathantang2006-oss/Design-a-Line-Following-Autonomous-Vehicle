#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

#define ENA 3
#define ENB 11
#define IN1 0
#define IN2 A5
#define IN3 A4
#define IN4 1

#define IRSensorLeft 13
#define IRSensorRight 12

const int leftEncoder = 2;
const int rightEncoder = A3;

volatile long leftCount = 0;
volatile long rightCount = 0;

float wheelDiameter = 0.065; 
float wheelCircumference = 3.14159 * wheelDiameter;
int pulsesPerRevolution = 20;

unsigned long startTime;
unsigned long stopTime;

bool moving = true;
bool pausedOnce = false; 

void leftEncoderISR() { leftCount++; }
void rightEncoderISR() { rightCount++; }

void setup() {
  lcd.begin(16, 2);
  startTime = millis();

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IRSensorLeft, INPUT_PULLUP);
  pinMode(IRSensorRight, INPUT_PULLUP);

  pinMode(leftEncoder, INPUT_PULLUP);
  pinMode(rightEncoder, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(leftEncoder), leftEncoderISR, RISING);
  attachInterrupt(digitalPinToInterrupt(rightEncoder), rightEncoderISR, RISING);
}

void loop() {

  float avgPulses = (leftCount + rightCount) / 3.25 ;
  float revolutions = avgPulses / pulsesPerRevolution;
  float distance = revolutions * wheelCircumference;  
  float timeNow = (millis() - startTime) / 1000.0;   

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("D:");
  lcd.print(distance, 2);
  lcd.print("m");

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(timeNow, 1);
  lcd.print("s");
  delay(50);

  if (!pausedOnce && distance >= 2.08) {
    stopMotors();
    delay(2000);
    turnLeft();

   

    pausedOnce = true;
  }

  bool leftsensor = digitalRead(IRSensorLeft);
  bool rightsensor = digitalRead(IRSensorRight);

  if (leftsensor == HIGH && rightsensor == HIGH) {
    moveForward();
  }
  else if (leftsensor == LOW && rightsensor == HIGH) {
    turnLeft();
  }
  else if (leftsensor == HIGH && rightsensor == LOW) {
    turnRight();
  }
  else {
    stop();
    if (moving) {
      moving = false;
      stopTime = millis();
      displayResults();
    }
  }

}

void moveForward() {
  analogWrite(ENA, 100);
  analogWrite(ENB, 108);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, 218);
  analogWrite(ENB, 216);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  delay(180);
}

void turnLeft() {
  analogWrite(ENA, 178);
  analogWrite(ENB, 178);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  delay(270);
}

void stop() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  delay(20000);
}

void displayResults() {
  float avgPulses = (leftCount + rightCount) / 3.25 ;
  float revolutions = avgPulses / pulsesPerRevolution;
  float distance = revolutions * wheelCircumference;

  float timeSeconds = (stopTime - startTime) / 1000.0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Final D:");
  lcd.print(distance, 2);
  lcd.print("m");

  lcd.setCursor(0, 1);
  lcd.print("Final T:");
  lcd.print(timeSeconds, 1);
  lcd.print("s");

  delay(5000);
}