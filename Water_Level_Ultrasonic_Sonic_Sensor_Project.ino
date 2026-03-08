#include <LiquidCrystal.h>

const int trigPin = 11;
const int echoPin = 12;

float duration;
float distanceCM;

int yellowLed = 2;
int greenLed = 3;
int redLed = 4;

int buzzer = 5;

int RS =6;
int E = 7;
int D4 = 8;
int D5 = 9;
int D6 = 10;
int D7 = A0;

LiquidCrystal lcd (RS, E, D4, D5, D6, D7);

void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
lcd.begin(16, 4);

pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
pinMode(yellowLed, OUTPUT);
pinMode(greenLed, OUTPUT);
pinMode(redLed, OUTPUT);
pinMode(buzzer, OUTPUT);

lcd.setCursor(0,0);
lcd.print("System Ready");
lcd.setCursor(0, 1);
lcd.print("Water Level Sensor");
lcd.setCursor(4,2);
lcd.print("Project");
delay(5000);
lcd.clear();
}

void loop() {

  // start with a clean signal
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // send trigger signal
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // return pulse duration in microseconds
  // if set to HIGH, pulseIn() waits for the to go from LOW to HIGH
  // stops timing when pin goes back low
  duration = pulseIn(echoPin, HIGH);
  // convert m/s to microsec
  //343m/s = 0.034microseconds
  distanceCM = (duration*0.034)/2;
  //print distance
   lcd.setCursor(0,0);
lcd.print("Water Level Sensor ");


  Serial.print("Distance:");
  Serial.print(distanceCM);
  Serial.println(" cm");
  delay(300);
  
  lcd.setCursor(4,2);
  if (distanceCM <=2){
    digitalWrite(buzzer, HIGH);
    lcd.print("Volume = MAXIMUM    ");
  }

    else if (distanceCM >= 2 && distanceCM <= 4){
  digitalWrite(buzzer, LOW);
  digitalWrite(redLed, HIGH);
  
lcd.print("Volume = FULL CUP    ");


}
  
  else if (distanceCM >4  && distanceCM <= 6){
  digitalWrite(greenLed, HIGH);
  
 
lcd.print("Volume = Medium   ");

  //digitalWrite(buzzer, HIGH);

}
 else if(distanceCM > 8  && distanceCM <=10){
  digitalWrite(yellowLed, HIGH);
  digitalWrite(buzzer, LOW);
lcd.print("Volume = Very Low   ");

 }
 
else{
   digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, LOW);
     digitalWrite(redLed, LOW);
      digitalWrite(buzzer, LOW);
      
  lcd.print("Cup is empty       ");
}

}

