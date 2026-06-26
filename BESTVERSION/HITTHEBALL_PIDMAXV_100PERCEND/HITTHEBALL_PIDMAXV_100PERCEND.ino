#include <POP32.h>
#include "PID_LEFT.h"
int Leftspeed, Rightspeed, Speed;                 ///ตัวแปรกำหนดค่าต่างๆ
int L3, L2, L1, CL, CR, R1, R2, BL, BR;           ///ตัวแปรเซนเซอร์
float Error, Integral, PreError, kp, ki, kd;      ///ตัวแปรPID
#define refL2 2324
#define refL1 2537
#define refCL 2343
#define refCR 2296
#define refR1 2464
#define refR2 2553
#define refBL 1348
#define refBR 1737


void setup() {
  oled.textSize(2);
  oled.text(0, 4, "INEX");
  oled.textSize(1);
  oled.text(3, 0, "Triamudomsuksa School of the Northeast");
  oled.text(7, 10, "OK to start");
  oled.show();
  kp = 5;  ///30
  ki = 0;
  kd = 15; 
  Speed = 40;
  Leftspeed = Speed + 0;
  Rightspeed = Speed + 0;
  servo(1, 0);
}
void loop() {
  if (in(16) == 0) {
    while (1) {
      beep(40);
      ao();
      delay(1000);
      TracJC(55);
      TracTee();  ///A///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///B///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///D///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///F///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///G///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///H///
      GoBack_LEFT();
      left();
      TracJC(55);
      left();
      TracJC(100);
      sl(80); delay(88); ao();
      left();  ///Checkpoint///*/
      ck(-50, 50, 2, 0);
      ao();
      delay(8500);
      TracJC(55);
      TracTee();  ///A///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///B///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///D///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///F///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///G///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///H///
      GoBack_LEFT();
      left();
      TracJC(55);
      left();
      TracJC(100);
      sl(80); delay(88); ao();
      left();  ///Checkpoint///*/
      ck(-50, 50, 2, 0);
      ao();
      delay(2500);
      ao();
      delay(1000);
      TracJC(55);
      TracTee();  ///A///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///B///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///C///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///D///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///E///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///F///
      GoBack();
      right();
      TracJC(55);
      left();
      TracTee();  ///G///
      GoBack();
      right();
      GoAway_LEFT();
      TracTee();  ///H///
      GoBack_LEFT();
      left();
      TracJC(55);
      left();
      TracJC(100);
      sl(80); delay(88); ao();
      left();  ///Checkpoint///*/
      ck(-50, 50, 2, 0);
      ao();
      delay(2500);
     
     

    }
  }
  if (sw_OK() == 1) {
    oled.clear();
    showADC();
  }
  if (SW_B() == 1) {
   servo(1, 100);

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
    oled.text(0, 9, "L2=%d  ", L2);
    oled.text(1, 9, "L1=%d  ", L1);
    oled.text(2, 9, "CL=%d  ", CL);
    oled.text(3, 9, "CR=%d  ", CR);
    oled.text(4, 9, "R1=%d  ", R1);
    oled.text(5, 9, "R2=%d  ", R2);
    oled.text(6, 9, "BL=%d  ", BL);
    oled.text(7, 9, "BR=%d  ", BR);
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
  //else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = 99;
  else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 0) && (R2 == 0)) Error = 100;
  //else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 1) && (R2 == 1)) Error = 101;
  //else if ((L2 == 1) && (L1 == 1) && (CL == 0) && (CR == 0) && (R1 == 0) && (R2 == 0)) Error = 102;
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

/*void TracJC() {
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
  }*/
void TracJC(int x) {
  Error = 0;
  PreError = 0;
  Integral = 0;
  while (Error < 99) {
    TracPID();
    if (Error == 100) {
      fd(Speed);
      delay(x);
      ao();
      delay(40);
      break;
    }
  }
}



///////INEX HIT THE BALL//////////


void right() {
  ck(50, -50, 5, 0);
  sl(80);
  sleep(50);
  ao();
  sleep(10);
}
void left() {
  ck(-50, 50, 0, 0);
  sr(80);
  sleep(50);
  ao();
  sleep(10);
}


void GoBack() {
  while (1) {
    ReadADC();
    if (BL > refBL && BR > refBR) {
      bk2(30, 30);
    }  else if (BL < refBL || BR < refBR) {
      bk(30);
      delay(80);
      sr(Speed); delay(40);
      ao();
      delay(20);
      break;
    }
  }
}
void GoBack_LEFT() {
  while (1) {
    ReadADC();
    if (BL > refBL && BR > refBR) {
      bk2(30, 30);
    }  else if (BL < refBL || BR < refBR) {
      bk(30);
      delay(80);
      sl(Speed); delay(40);
      ao();
      delay(20);
      break;
    }
  }
}

  void GoAway_LEFT() {  ///เดินหน้า(แท็กเส้น)///
  oled.clear();
  oled.text(4, 10, " GO LEFT");
  oled.show();
  while (1) {
    ReadADC();
    if (L2 > refL2 && L1 > refL1 && CL < refCL && CR < refCR && R1 > refR1 && R2 > refR2) {
      fd2(Speed, Speed);
    } else if (L2 > refL2 && L1 > refL1 && CL < refCL && CR > refCR && R1 > refR1 && R2 > refR2) {
      sl(25);
    } else if (L2 > refL2 && L1 > refL1 && CL > refCL && CR < refCR && R1 > refR1 && R2 > refR2) {
      sr(25);
    } else if (L2 > refL2 && L1 < refL1 && CL < refCL && CR > refCR && R1 > refR1 && R2 > refR2) {
      sl(30);
    } else if (L2 > refL2 && L1 < refL1 && CL > refCL && CR > refCR && R1 > refR1 && R2 > refR2) {
      sl(30);
    }  else if (L2 < refL2 && L1 > refL1 && CL > refCL && CR > refCR && R1 > refR1 && R2 > refR2) {
      sl(30);
    }  //////ขวา
    else if (L2 > refL2 && L1 > refL1 && CL > refCL && CR < refCR && R1 < refR1 && R2 > refR2) {
      sr(30);
    } else if (L2 > refL2 && L1 > refL1 && CL > refCL && CR > refCR && R1 < refR1 && R2 > refR2) {
      sr(25);
    } else if (L2 > refL2 && L1 > refL1 && CL > refCL && CR > refCR && R1 < refR1 && R2 < refR2) {
      sr(30);
    } else if (L2 > refL2 && L1 > refL1 && CL > refCL && CR > refCR && R1 > refR1 && R2 < refR2) {
      sr(30);
    } else if (L2 < refL2 && L1 < refL1 && CL < refCL) {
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
  TracJC(0); ao(); delay(80);   servo(1, 100); delay(200);
  servo(1, 0); delay(300);
}


/////CK/////
void ck(int p1, int p2, int s, int c) {
  while (1) {
    fd2(p1, p2);

    if (c == 1)  // ไปจนกว่าจะเห็นขาว
    {
      ReadADC();
      if (s == 0 && L2 > refL2) {
        ao();
        break;
      }
      if (s == 1 && L1 > refL1) {
        ao();
        break;
      }
      if (s == 2 && CL > refCL) {
        ao();
        break;
      }
      if (s == 3 && CR > refCR) {
        ao();
        break;
      }
      if (s == 4 && R1 > refR1) {
        ao();
        break;
      }
      if (s == 5 && R2 > refR2) {
        ao();
        break;
      }
    }
    if (c == 0)  // ไปจนกว่าจะเห็นดำ
    {
      ReadADC();
      if (s == 0 && L2 < refL2) {
        ao();
        break;
      }
      if (s == 1 && L1 < refL1) {
        ao();
        break;
      }
      if (s == 2 && CL < refCL) {
        ao();
        break;
      }
      if (s == 3 && CR < refCR) {
        ao();
        break;
      }
      if (s == 4 && R1 < refR1) {
        ao();
        break;
      }
      if (s == 5 && R1 < refR2) {
        ao();
        break;
      }
    }
  }
}
///////////LEFT/////////

void ReadADC_LEFT() {
  L2 = analog(0);
  L1 = analog(1);
  CL = analog(2);
  CR = analog(3);
  R1 = analog(4);
  R2 = analog(5);
  BL = analog(6);
  BR = analog(7);
}

void ConvertADC_LEFT() {  /////ชุดคำสั่งที่ใช้สำหรับเปลี่ยนค่าตัวแปรให้ค่าเสมือนเป็น Digital
  ReadADC_LEFT();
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
void CalError_LEFT() {  ////ชุดคำสั่งที่ใช้เช็คเซนเซอร์เพื่อหาค่า ERROR
  ConvertADC_LEFT();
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
  //else if ((L2 == 1) && (L1 == 1) && (CL == 1) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = 99;
  else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 1) && (R2 == 1) || (L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 1) && (R1 == 1) && (R2 == 1)) Error = 100;
  //else if ((L2 == 0) && (L1 == 0) && (CL == 0) && (CR == 0) && (R1 == 1) && (R2 == 1)) Error = 101;
  /// else if ((L2 == 1) && (L1 == 1) && (CL == 0) && (CR == 0) && (R1 == 0) && (R2 == 0)) Error = 102;
}
void TracPID_LEFT() {  ///ชุดคำสั่งสมการPID
  int Output, LeftOutput, RightOutput;
  CalError_LEFT();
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

/*void GoAway_LEFT() {
  Error = 0;
  PreError = 0;
  Integral = 0;
  while (Error < 99) {
    TracPID_LEFT();
    if (Error == 100) {
      fd(30);
      delay(55);
      sl(80);
      sleep(50);
      ao();
      delay(70);
      left();
      break;
    }
  }
}
///////////
void GoAway_LEFTs() {                                      ///เดินหน้า(แท็กเส้น)///
  ReadADC();
  while (true) {
    if (L1 > refL1 && L2 > refL2 && R1 > refR1 && R2 > refR2) {
      fd(30);
    }
    else if (L1 < refL1 && R1 > refR1) {
      sl(40);
    }
    else if (L1 > refL1 && R1 < refR1) {
      sr(40);
    }
    else if (L2 > refL2 && R2 < refR2) {
      sr(50);
    }
    else if (L2 < refL2 && R2 > refR2) {
      sl(50);
    }
    else if (L1 < refL1 && L2 < refL2) {
      fd(Speed);
      delay(55);
      sl(80);
      sleep(50);
      ao();
      delay(70);
      left();
      break;
    }
  }
}*/
