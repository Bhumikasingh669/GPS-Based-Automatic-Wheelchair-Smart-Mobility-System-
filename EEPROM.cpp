#include <Arduino.h>
#include <SoftwareSerial.h>
#include <EEPROM.h>

#define xPin1 A0
#define yPin1 A1
#define xPin2 A2
#define yPin2 A3

#define obstacleSensor 2

#define m1a 3
#define m1b 4
#define m2a 5
#define m2b 6

#define voiceModeSw 7

#define setGyro 8

#define rxPin 9
#define txPin 10
#define enable 11
#define red 12
#define green 13

#define gyroSignal A2
#define obstacle A3

SoftwareSerial bt(txPin,rxPin);

int address = 0;
int xRes = 0;
int yRes = 0;
int refX = 0;
int refY = 0;
int gyroX = 0;
int gyroY = 0;
String command = "";


void EEPROMWriteInt(int address, int value){
  byte two = (value & 0xFF);
  byte one = ((value >> 8) & 0xFF);
  
  EEPROM.update(address, two);
  EEPROM.update(address + 1, one);
}
 
int EEPROMReadInt(int address){
  long two = EEPROM.read(address);
  long one = EEPROM.read(address + 1);
 
  return ((two << 0) & 0xFFFFFF) + ((one << 8) & 0xFFFFFFFF);
}

/*

void blink(){
if (digitalRead(obstacleSensor) == false){
  digitalWrite(enable,LOW);
}else{
  digitalWrite(enable,HIGH);
}
}
*/

void stop(){
  //Serial.println("Stop");
  digitalWrite(m1a,LOW);//left
  digitalWrite(m1b,LOW);
  digitalWrite(m2a,LOW);//right
  digitalWrite(m2b,LOW);
}

void forward(){
  //Serial.println("Forward");
  if (digitalRead(obstacleSensor) == true){
  digitalWrite(m1a,HIGH);//left
  digitalWrite(m1b,LOW);
  digitalWrite(m2a,HIGH);//right
  digitalWrite(m2b,LOW);
  }else{
    digitalWrite(obstacle,HIGH);
    stop();
    delay(100);
  }
}

void backword(){
  //Serial.println("Backward");
  if (digitalRead(obstacleSensor) == true){
  digitalWrite(m1a,LOW);//left
  digitalWrite(m1b,HIGH);
  digitalWrite(m2a,LOW);//right
  digitalWrite(m2b,HIGH);
  }else{
    digitalWrite(obstacle,HIGH);
    stop();
    delay(100);
  }
}

void left(){
  //Serial.println("Left");
  if (digitalRead(obstacleSensor) == true){
  digitalWrite(m1a,LOW);//left
  digitalWrite(m1b,HIGH);
  digitalWrite(m2a,HIGH);//right
  digitalWrite(m2b,LOW);
  }else{
    digitalWrite(obstacle,HIGH);
    stop();
    delay(100);
  }
}

void right(){
  //Serial.println("Right");
  if (digitalRead(obstacleSensor) == true){

  digitalWrite(m1a,HIGH);//left
  digitalWrite(m1b,LOW);
  digitalWrite(m2a,LOW);//right
  digitalWrite(m2b,HIGH);
  }else{
    digitalWrite(obstacle,HIGH);
  stop();
  delay(100);
  }

}


int readX(){//A0
  int a = 0;
  int z = 0;
  a = analogRead(A0);
  return a;
  
}

int readY(){//A1
  int a = 0;
  int z = 0;
    a = analogRead(A1);
  
  return a;
  
}




void setup() {
  // put your setup code here, to run once:
  delay(1000);
  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);
  digitalWrite(red,LOW);
  digitalWrite(green,LOW);
  pinMode(gyroSignal,OUTPUT);
  digitalWrite(gyroSignal,LOW);
  pinMode(obstacle,OUTPUT);
  digitalWrite(obstacle,LOW);
  pinMode(obstacleSensor,INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("wheel chair");
  delay(500);
  bt.begin(9600);
  pinMode(m1a,OUTPUT);
  pinMode(m1b,OUTPUT);
  pinMode(m2a,OUTPUT);
  pinMode(m2b,OUTPUT);
  digitalWrite(m1a,LOW);
  digitalWrite(m1b,LOW);
  digitalWrite(m2a,LOW);
  digitalWrite(m2b,LOW);
  pinMode(voiceModeSw,INPUT_PULLUP);
  pinMode(setGyro,INPUT_PULLUP);
  delay(1000);
  refX = EEPROMReadInt(0);
  refY = EEPROMReadInt(2);
  pinMode(enable,OUTPUT);
  digitalWrite(enable,HIGH);
  //attachInterrupt(digitalPinToInterrupt(obstacleSensor),blink,CHANGE);


}

void loop() {
  // calibrate gyro
  if (digitalRead(setGyro) == false){
    refX = readX();
    refY = readY();
    EEPROMWriteInt(0,refX);
    EEPROMWriteInt(2,refY);
    Serial.println(refX);
    Serial.println(refY);
    Serial.println("stored");
    for (int i = 0; i < 10; i ++){
      digitalWrite(red,!digitalRead(red));
      digitalWrite(green,!digitalRead(green));
      delay(100);
    }
    do{
      delay(200);
    }while(digitalRead(setGyro) == false);  
}// calibrate gyro

  digitalWrite(gyroSignal,LOW);
  digitalWrite(red,LOW);
  digitalWrite(green,LOW);
  gyroX = readX();
  gyroY = readY();
  if (gyroX > refX + 20){
    Serial.println("gyro error");
    digitalWrite(red,HIGH);
    digitalWrite(gyroSignal,HIGH);
    delay(500);
  }

  if (gyroX < refX - 20){
    digitalWrite(red,HIGH);
    digitalWrite(gyroSignal,HIGH);
    delay(500);
  }

  if (gyroY > refY + 20){
    digitalWrite(green,HIGH);
    digitalWrite(gyroSignal,HIGH);
    delay(500);
  }

  if (gyroY < refY - 20){
    digitalWrite(green,HIGH);
    digitalWrite(gyroSignal,HIGH);
    delay(500);
  }
  
if (digitalRead(obstacleSensor) == false){
  digitalWrite(obstacle,HIGH);
}else{
  digitalWrite(obstacle,LOW);
}

  if (digitalRead(voiceModeSw) == true){// voice mode selected
     if (bt.available() > 10){
      Serial.println("voice");
      delay(5);
      command = "";
      command = bt.readStringUntil('#');
      Serial.print("commanD=");
      Serial.println(command);
      if(command == "move forward"){
        forward();
      }else if(command == "move backward"){
        backword();
      }else if(command == "turn turn left"){
        left();
      }else if(command == "turn turn right"){
        right();
      }else if(command == "turn stop stop") {
        stop();
 }

    }

  }else{//gyro mode select// or car mode selected
    if (bt.available() > 0){
      char b = bt.read();
      //Serial.println(b);
      switch (b){
        case 'F':
        forward();
        break;

        case 'B':
        backword();
        break;

        case 'L':
        left();
        break;

        case 'R':
        right();
        break;

        case 'S':
        stop();
        break;
      }

    }

  }
}