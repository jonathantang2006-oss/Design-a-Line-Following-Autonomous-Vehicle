#include <LiquidCrystal.h>


LiquidCrystal lcd(8, 9, 4, 5, 6, 7);  
#define ENA 3   
#define ENB 11   
#define IN1 1   
#define IN2 2
#define IN3 12  
#define IN4 13

unsigned long startTime;
float elapsedTime = 0.0;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  lcd.begin(16, 2);
  lcd.print("Starting...");

  delay(1000);
  lcd.clear();
  lcd.print("Running...");
  startTime = millis();
}

void loop() {
  elapsedTime = (millis() - startTime) / 1000.0;

  if (elapsedTime <= 10.0) {
    analogWrite(ENA, 120); 
    analogWrite(ENB, 140);

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Time: ");
    lcd.print(elapsedTime, 2);
    lcd.print("s  ");
  } else {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Run Complete   ");
    lcd.setCursor(0, 1);
    lcd.print("Time: 10.00s   ");
  }
}