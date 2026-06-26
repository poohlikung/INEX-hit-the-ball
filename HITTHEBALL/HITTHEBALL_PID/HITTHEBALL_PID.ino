#include <POP32.h>
int Leftspeed, Rightspeed, Speed;                 ///ตัวแปรกำหนดค่าต่างๆ
int L2, L1, C, R1, R2, BL, BR;                    ///ตัวแปรเซนเซอร์
float Error, Integral, PreError, kp, ki, kd;      ///ตัวแปรPID
int Point, StartPoint, EndPoint, a, b, TurnType;  ///ตัวแปรจุดต่างๆ
int PositionX[11] = { 0, 2, 4, 5, 3, 1, -1, -3, 1, 0, -2 };
int PositionY[11] = { 0, -7, -5, -4, -2, 0, 2, 4, -7, -8, -1 };
#define refL2 2599
#define refL1 2322
#define refR1 2397
#define refR2 2499
#define refBL 1590
#define refBR 1993

void setup() {
  oled.textSize(2);
  oled.text(0, 4, "INEX");
  oled.textSize(1);
  oled.text(3, 0, "Triamudomsuksa School of the Northeast");
  oled.text(7, 10, "OK to start");
  oled.show();

  kp = 40;
  ki = 0;
  kd = 0;
  Speed = 40;
  Leftspeed = Speed + 0;
  Rightspeed = Speed + 0;
}
void loop() {
  if(in(7)==1){
  waitSW_OK();
  TracJC();
  TracJC();  ///A///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///B///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///C///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///D///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///E///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///F///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///G///
  GoBack();
  right();
  GoAway_LEFT();
  TracJC();  ///H///
  GoBack();
  left();
  TracJC();
  left();
  TracJC();
  left();  ///Checkpoint///
  }
  else if(sw_OK()==1){
    showADC();
    }
  /* forwardDelay(500);   ///เดินหน้าด้วย 0.5 วิ
  StartPoint = 9;       ///เริ่มจากจุด 9
  EndPoint = 1;         ///หยุดที่จุด 1
  MoveZ1toZ2();         ///สั่งให้ทำงาน
  TurnRight();          ///เลี้ยวขวา
  

  */
}

void ReadADC() {
  L2 = analog(0);
  L1 = analog(1);
  C = analog(2);
  R1 = analog(3);
  R2 = analog(4);
  BL = analog(5);
  BR = analog(6);
}
void showADC() {  ////ชุดคำสั่งสำหรับวัดค่าแสง
  while (1) {
    ReadADC();
    oled.text(1, 0, "L2=%d  ", L2);
    oled.text(2, 0, "L1=%d  ", L1);

    oled.text(4, 0, "R1=%d  ", R1);
    oled.text(5, 0, "R2=%d  ", R2);
    oled.text(6, 0, "BL=%d  ", BL);
    oled.text(7, 0, "BR=%d  ", BR);
    oled.show();
    delay(100);
  }
}

void ConvertADC() {  /////ชุดคำสั่งที่ใช้สำหรับเปลี่ยนค่าตัวแปรให้ค่าเสมือนเป็น Digital
  ReadADC();
  if (L2 < refL2) L2 = 0;
  else L2 = 1;
  if (L1 < refL1) L1 = 0;
  else L1 = 1;
  if (R2 < refR2) R2 = 0;
  else R2 = 1;
  if (R1 < refR1) R1 = 0;
  else R1 = 1;
}
void CalError() {  ////ชุดคำสั่งที่ใช้เช็คเซนเซอร์เพื่อหาค่า ERROR
  ConvertADC();
  if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 0)) Error = 3;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 0) && (R2 == 0)) Error = 2;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 0) && (R2 == 1)) Error = 1;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = 0;
  else if ((L2 == 1) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = -1;
  else if ((L2 == 0) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = -2;
  else if ((L2 == 0) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = -3;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = 99;
  else if ((L2 == 0) && (L1 == 0) && (R1 == 0) && (R2 == 0)) Error = 100;
  else if ((L2 == 0) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = 101;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 0) && (R2 == 0)) Error = 102;
}
void TracPID() {  ///ชุดคำสั่งสมการPID
  int Output, LeftOutput, RightOutput;
  CalError();
  Output = (kp * Error) + (ki * Integral) + (kd * (Error - PreError));  ////สมการPID
  LeftOutput = Leftspeed + Output;
  RightOutput = Rightspeed - Output;
  if (LeftOutput > 100) LeftOutput = 100;
  if (RightOutput > 100) RightOutput = 100;
  if (LeftOutput < 0) LeftOutput = 0;
  if (RightOutput < 0) RightOutput = 0;
  fd2(LeftOutput, RightOutput);
  PreError = Error;
  Integral += Error;
}
void TracJCPID() {
  Error = 0;
  PreError = 0;
  Integral = 0;
  while (Error < 99) {
    TracPID();
    if (Error == 100) {
      fd(Speed);
      delay(30);
      ao();
      break;
    }
  }
}

void TracJC() {
  while (true) {
    TracJCPID();
    if (L1 < refL1 && R1 < refR1) {
      fd(Speed);
      delay(30);
      ao();
      break;
    }
  }
}

///////INEX HIT THE BALL//////////
void menu() {  ///เข้าหน้าเมนู(หน้าหลัก)///
  oled.textSize(2);
  oled.text(0, 4, "INEX");
  oled.textSize(1);
  oled.text(3, 0, "Triamudomsuksa School of the Northeast");
  oled.text(7, 10, "OK to start");
  oled.show();
  while (1) {
    if (in(7) == 1) {
      while (true)
        ;
      TracJC();
      TracJC();  ///A///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///B///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///D///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///F///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///G///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///H///
      GoBack();
      left();
      TracJC();
      left();
      TracJC();
      left();  ///Checkpoint///
    }
    if (SW_A() == 1) {
      showADC();
    }
  }
}

void right() {
  while (true) {
    ReadADC();
    sr(40);
    if (R2 < refR2) {

      sr(40);
      delay(50);
      ao();
      break;
    }
  }
}
void left() {
  while (true) {
    ReadADC();
    sl(40);
    if (L2 < refL2) {

      sl(40);
      delay(50);
      ao();
      break;
    }
  }
}
void GoBack() {
  while (1) {
    ReadADC();
    if (BL > refBL && BR > refBR) {
      bk2(40,40);
    } else if (BL < refBL && BR > refBR) {
     sl(40);
    }else if (BL > refBL && BR < refBR) {
      sr(40);
    } else if (BL < refBL && BR < refBR) {
      bk(40); delay(80); ao();
      break;
    }
  }
}

void GoAway_LEFT() {  ///เดินหน้า(แท็กเส้น)///
  while (1) {
    ReadADC();
    if (L2 > refL2 && L1 > refL1 && R1 > refR1 && R2 > refR2) {
      fd2(Speed, Speed);
    } if (L2 > refL2 && R2 < refR2&&L1 > refL1 && R1 > refR1) {
      sr(60);
    } if (L2 < refL2 && R2 > refR2&&L1 > refL1 && R1 > refR1) {
      sl(60);
    } if (L1 > refL1 && R1 < refR1 && L2 > refL2 && R2 > refR2) {
      sr(40);
    } if (L1 < refL1 && R1 > refR1 && L2 > refL2 && R2 > refR2) {
      sl(40);
    } if (L1 < refL1 && L2 < refL2 && R1 > refR1 && R2 > refR2) {
      fd2(Speed, Speed);
      sleep(60); ao(); delay(5);
      left();
      break;
    }
  }
}