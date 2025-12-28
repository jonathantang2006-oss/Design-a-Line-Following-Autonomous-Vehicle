int IN1 = 2, IN2 = 12, IN3 = 13, IN4 = A1, ENA = 3, ENB = 11;


void setup() {
  Serial.begin(9600);

  int motorPins[] = {IN1,IN2,IN3,IN4,ENA,ENB};
  for(int i=0;i<6;i++) pinMode(motorPins[i], OUTPUT);


}

void loop() {
  if(Serial.available()){            
    char bt = Serial.read();  

    if(bt=='F') forward(255,255);   
    if(bt=='B') reverse(255,255);   
    if(bt=='L') left(255,255);     
    if(bt=='R') right(255,255);    
    if(bt=='S') stop();       
  }

}

void forward(int leftSpeed, int rightSpeed){
  analogWrite(ENA,rightSpeed); analogWrite(ENB,leftSpeed);
  digitalWrite(IN1, LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4,HIGH);
}

void reverse(int leftSpeed, int rightSpeed){
  analogWrite(ENA,rightSpeed); analogWrite(ENB,leftSpeed);
  digitalWrite(IN1, HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4,LOW);
}

void left(int leftSpeed, int rightSpeed){
  analogWrite(ENA,rightSpeed); analogWrite(ENB,leftSpeed);
  digitalWrite(IN1, HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4,HIGH);
}

void right(int leftSpeed, int rightSpeed){
  analogWrite(ENA,rightSpeed); analogWrite(ENB,leftSpeed);
  digitalWrite(IN1, LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4,LOW);
}

void stop(){
  digitalWrite(IN1, LOW); digitalWrite(IN2,LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4,LOW);
}