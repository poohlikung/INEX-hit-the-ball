#include <POP32.h>
int Leftspeed, Rightspeed, Speed;                 ///ตัวแปรกำหนดค่าต่างๆ
int L3, L2, L1, CL, CR, R1, R2, BL, BR;           ///ตัวแปรเซนเซอร์
float Error, Integral, PreError, kp, ki, kd;      ///ตัวแปรPID
int Point, StartPoint, EndPoint, a, b, TurnType;  ///ตัวแปรจุดต่างๆ
int PositionX[11] = { 0, 2, 4, 5, 3, 1, -1, -3, 1, 0, -2 };
int PositionY[11] = { 0, -7, -5, -4, -2, 0, 2, 4, -7, -8, -1 };
#define refL2 2435
#define refL1 2531
#define refCL 2475
#define refCR 2430
#define refR1 2588
#define refR2 2683
#define refBL 2090
#define refBR 2405

void setup() {
  oled.textSize(2);
  oled.text(0, 4, "INEX");
  oled.textSize(1);
  oled.text(3, 0, "Triamudomsuksa School of the Northeast");
  oled.text(7, 10, "OK to start");
  oled.show();
  kp = 10;  ///30
  ki = 0;
  kd = 10;
  Speed = 45;
  Leftspeed = Speed + 0;
  Rightspeed = Speed + 0;
}
void loop() {
  if (in(16) == 0) {
    while (1) {
     TracJC();
     /* TracJC();
      TracTee();  ///A///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///B///
      GoBack();
      right();
      TracJC();
      left();
      TracTee();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///D///
      GoBack();
      right();
      TracJC();
      left();
      TracTee();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///F///
      GoBack();
      right();
      TracJC();
      left();
      TracTee();  ///G///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///H///
      GoBack();
      ao();
      delay(100);
      left();
      ao();
      delay(100);
      TracJC();
      left();
      TracJC();
      left();  ///Checkpoint///*/
    }
  }
  if (sw_OK() == 1) {
    oled.clear();
    showADC();
  }
  if (SW_B() == 1) {
    TracJCA();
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
  CL = analog(2);
  CR = analog(3);
  R1 = analog(4);
  R2 = analog(5);
  BL = analog(6);
  BR = analog(7);
}
void showADC() {  ////ชุดคำสั่งสำหรับวัดค่าแสง
  while (1) {
    ReadADC();
    oled.text(0, 0, "L2=%d  ", L2);
    oled.text(1, 0, "L1=%d  ", L1);
    oled.text(2, 0, "CL=%d  ", CL);
    oled.text(3, 0, "CR=%d  ", CR);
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
  if (CL < refCL) CL = 0;
  else CL = 1;
  if (CR < refCR) CR = 0;
  else CR = 1;
}
void CalError() {  ////ชุดคำสั่งที่ใช้เช็คเซนเซอร์เพื่อหาค่า ERROR
  ConvertADC();
  if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 0)) Error = 5;
  else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 0) && (R2 == 0)) Error = 4;
  else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 0) && (R2 == 1)) Error = 3;
  else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 0) && (R1 == 0) && (R2 == 1)) Error = 2;
  else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 0) && (R1 == 1) && (R2 == 1)) Error = 1;
  else if ((L2 == 1) && (L1 == 1) && (CL == 0) && (CR == 0) && (R1 == 1) && (R2 == 1)) Error = 0;
  else if ((L2 == 1) && (L1 == 1) && (CL == 0) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = -1;
  else if ((L2 == 1) && (L1 == 0) && (CL == 0) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = -2;
  else if ((L2 == 1) && (L1 == 0) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = -3;
  else if ((L2 == 0) && (L1 == 0) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = -4;
  else if ((L2 == 0) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = -5;
  else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = 99;
  else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 0) && (R2 == 0)) Error = 100;
  else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 1) && (R2 == 1)) Error = 101;
  else if ((L2 == 1) && (L1 == 1) && (CL == 0) && (CR == 0) && (R1 == 0) && (R2 == 0)) Error = 102;
}
void TracPID() {  ///ชุดคำสั่งสมการPID
  int Output, LeftOutput, RightOutput;
  CalError();
  Output = (kp * Error) + (ki * Integral) + (kd * (Error - PreError));  ////สมการPID
  LeftOutput = Leftspeed + Output;
  RightOutput = Rightspeed - Output;
  if (LeftOutput > 100) LeftOutput = 100;
  if (RightOutput > 100) RightOutput = 100;
  if (LeftOutput < -100) LeftOutput = -100;
  if (RightOutput < -100) RightOutput = -100;
  fd2(LeftOutput, RightOutput);
  PreError = Error;
  Integral += Error;
}

void TracJC() {
 while(1){
  Error = 0;
  PreError = 0;
  Integral = 0;
  while (Error < 99) {
    TracPID();
    if (Error == 100) {
      fd(Speed);
      delay(100);
      ao();
      break;
    }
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
      TracJC();
      left();
      TracJC();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///D///
      GoBack();
      right();
      TracJC();
      left();
      TracJC();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracJC();  ///F///
      GoBack();
      right();
      TracJC();
      left();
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
      delay(50);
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
      delay(50);
      break;
    }
  }
}
void GoBack() {
  while (1) {
    ReadADC();
    if (BL > refBL && BR > refBR) {
      bk2(30, 30);
    } else if (BL < refBL && BR > refBR) {
      sr(40);
    } else if (BL > refBL && BR < refBR) {
      sl(40);
    } else if (BL < refBL && BR < refBR) {
      bk(30);
      delay(80);
      ao();

      break;
    }
  }
}

void GoAway_LEFT() {  ///เดินหน้า(แท็กเส้น)///
  while (1) {
    ReadADC();
    if (L2 > refL2 && L1 > refL1 && R1 > refR1 && R2 > refR2) {
      fd2(Speed, Speed);
    } else if (L2 > refL2 && R2 < refR2 && L1 > refL1 && R1 > refR1) {
      sr(45);
    } else if (L2 < refL2 && R2 > refR2 && L1 > refL1 && R1 > refR1) {
      sl(45);
    } else if (L1 > refL1 && R1 < refR1 && L2 > refL2 && R2 > refR2) {
      sr(25);
    } else if (L1 < refL1 && R1 > refR1 && L2 > refL2 && R2 > refR2) {
      sl(25);
    }
    if (L2 < refL1 && L2 < refL1) {
      fd2(Speed, Speed);
      sleep(140);
      ao();
      delay(10);
      left();
      break;
    }
  }
}
void TracTee() {  ///เดินหน้า(แท็กเส้น)///
  while (1) {
    ReadADC();
    if (L2 > refL2 && L1 > refL1 && R1 > refR1 && R2 > refR2) {
      fd2(Speed, Speed);
    }
    if (L2 > refL2 && R2 < refR2 && L1 > refL1 && R1 > refR1) {
      sr(60);
    }
    if (L2 < refL2 && R2 > refR2 && L1 > refL1 && R1 > refR1) {
      sl(60);
    }
    if (L1 > refL1 && R1 < refR1 && L2 > refL2 && R2 > refR2) {
      sr(40);
    }
    if (L1 < refL1 && R1 > refR1 && L2 > refL2 && R2 > refR2) {
      sl(40);
    }
    if (L1 < refL1 && L2 < refL2 && R1 < refR1 && R2 < refR2) {
      ao();
      delay(100);
      break;
    }
  }
}

//////////PID TRACLEFT//////


void CalErrar() {  ////ชุดคำสั่งที่ใช้เช็คเซนเซอร์เพื่อหาค่า ERROR
  ConvertADC();
  if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 0)) Error = 3;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 0) && (R2 == 0)) Error = 2;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 0) && (R2 == 1)) Error = 1;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = 0;
  else if ((L2 == 1) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = -1;
  else if ((L2 == 0) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = -2;
  else if ((L2 == 0) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = -3;
  else if ((L2 == 1) && (L1 == 1) && (R1 == 1) && (R2 == 1)) Error = 99;
  else if ((L2 == 0) && (L1 == 0) && (R1 == 1) && (R2 == 1)) Error = 100;
}
void TracPIDA() {  ///ชุดคำสั่งสมการPID
  int Output, LeftOutput, RightOutput;
  CalErrar();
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
void TracJCPIDA() {
  Error = 0;
  PreError = 0;
  Integral = 0;
  while (Error < 99) {
    TracPID();
    if (Error == 100) {
      fd(Speed);
      delay(30);
      ao();
      left();
      break;
    }
  }
}

void TracJCA() {
  while (true) {
    TracJCPIDA();
    if (L1 < refL1 && L2 < refL2) {
      fd(Speed);
      delay(30);
      ao();
      left();
      break;
    }
  }
}
