#include <Servo.h>
Servo myservo1, myservo2, myservo3, myservo4;
int ang1;
int ang2;
int ang3;
int ang4;
int val1=67;

int val2=110;
int val3=90;
int val4=90;
int vrPin1=A0;
int vrPin2=A1;
int vrPin3=A2;
int vrPin4=A3;

void setup(){
Serial.begin(9600);
myservo1.write(val1);
myservo2.write(val2);
myservo3.write(val3);
myservo4.write(val4);
}
void loop(){
myservo1.attach(6);
myservo2.attach(7);
myservo3.attach(5);
myservo4.attach(9);
  ang1=analogRead(vrPin1);
  ang2=analogRead(vrPin2);
  ang3=analogRead(vrPin3);
  ang4=analogRead(vrPin4);
delay(15);

if((ang1 > 600) && (val1 < 175)){ val1 = val1 + 2;}
if((ang1 < 400) && (val1 > 5)){ val1 = val1 - 2;}
myservo1.write(180 - val1);
Serial.print("M1:");
Serial.println(180 - val1);

if((ang2>600)&&(val2<165)){ val2=val2+2;}//因馬達顛倒，如果數據與實際相反變號 出現問題:正負調整無效
if((ang2<400)&&(val2>20)){ val2=val2-2;}//因馬達顛倒，如果數據與實際相反變號
myservo2.write(val2);
Serial.print(" M2:") ;
Serial .print(val2 ) ;

if((ang3>700)&&(val3<165)){
  val3=val3+2;
  }
if((ang3<500)&&(val3>20)){
  val3=val3-2;
  }
myservo3.write(val3);
Serial.print("  M3:") ;
Serial .print(val3 ) ;

if((ang4>600)&&(val4<145)){val4=val4+2;}
if((ang4<400)&&(val4>75)){ val4=val4-2;}
myservo4.write(val4);
Serial.print("  M4:") ;
Serial .println(val4 ) ;

delay(20);
}

