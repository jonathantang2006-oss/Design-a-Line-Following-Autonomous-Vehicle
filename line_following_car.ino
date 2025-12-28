#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

#define ENA 3  
#define ENB 11  
#define IN1 0  
#define IN2 12
#define IN3 13  
#define IN4 1
#define IRSensorLeft A5
#define IRSensorRight A4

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

void leftEncoderISR() {
  leftCount++;
}
void rightEncoderISR() {
  rightCount++;
}

void setup() {
  lcd.begin(16, 2);
  startTime = millis();

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IRSensorLeft, INPUT);
  pinMode(IRSensorRight, INPUT);

  pinMode(leftEncoder, INPUT_PULLUP);
  pinMode(rightEncoder, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(leftEncoder), leftEncoderISR, RISING);
  attachInterrupt(digitalPinToInterrupt(rightEncoder), rightEncoderISR, RISING);

}

void loop() {
  bool leftsensor = digitalRead(IRSensorLeft);
  bool rightsensor = digitalRead(IRSensorRight);


  if (leftsensor == HIGH && rightsensor == HIGH) {
    moveForward();
  }
  else if (leftsensor == HIGH && rightsensor == LOW) {
    turnLeft();
  }
  else if (leftsensor == LOW && rightsensor == HIGH) {
    turnRight();
  }
  else {
    stopMotors();
    if (moving) {
      moving = false;
      stopTime = millis();
      displayResults();
    }
  }
  delay(100);
}

void moveForward() {
  analogWrite(ENA, 100); 
  analogWrite(ENB, 100);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, 250);
  analogWrite(ENB, 230);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  delay(150);
}

void turnLeft() {
  analogWrite(ENA, 250);
  analogWrite(ENB, 230);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void displayResults() {
  float avgPulses = (leftCount + rightCount) / 2.0;
  float revolutions = avgPulses / pulsesPerRevolution;
  float distance = (revolutions * wheelCircumference)/2;

  float timeSeconds = (stopTime - startTime) / 1000.0;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dist:");
  lcd.print(distance, 2);
  lcd.print(" m");

  lcd.setCursor(0, 1);
  lcd.print("Time:");
  lcd.print(timeSeconds, 2);
  lcd.print(" s");
  delay(3000);

}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  delay(20000); 
}