#include <TM1637.h>
#include <PinChangeInterrupt.h>

#define CLK 2
#define DIO 3
TM1637 display(CLK, DIO);

const int redPin = 10;
const int yellowPin = 7;
const int greenPin = 12;
const int intPin = 6;   // 用D6做引脚变化中断

bool emergency = false;

void setup() {
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(intPin, INPUT_PULLUP);

  // 引脚变化中断，下降沿触发
  attachPinChangeInterrupt(digitalPinToPinChangeInterrupt(intPin), emergencyISR, FALLING);

  display.set(7);
}

void emergencyISR(){
  emergency = !emergency;
}

void loop() {
  if(emergency){
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(yellowPin, LOW);
    display.display(0);
    Serial.println("【紧急模式】交通灯强制红灯！");
    delay(1000);
    return;
  }

  //红灯5s
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, LOW);
  for(int i = 5; i >= 0; i--){
    display.display(i);
    delay(1000);
    if(emergency) return;
  }
  //绿灯5s
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  digitalWrite(yellowPin, LOW);
  for(int i = 5; i >= 0; i--){
    display.display(i);
    delay(1000);
    if(emergency) return;
  }
  //黄灯2s
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, HIGH);
  for(int i = 2; i >= 0; i--){
    display.display(i);
    delay(1000);
    if(emergency) return;
  }
}
