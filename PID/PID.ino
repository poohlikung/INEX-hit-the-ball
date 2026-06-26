#include <POP32.h>
int Leftspeed, Rightspeed, Speed;                 ///ตัวแปรกำหนดค่าต่างๆ
int L2, L1, C, R1, R2;                            ///ตัวแปรเซนเซอร์
float Error, Integral, PreError, kp, ki, kd;      ///ตัวแปรPID
int Point, StartPoint, EndPoint, a, b, TurnType;  ///ตัวแปรจุดต่างๆ
int PositionX[11] = { 0, 2, 4, 5, 3, 1, -1, -3, 1, 0, -2 };
int PositionY[11] = { 0, -7, -5, -4, -2, 0, 2, 4, -7, -8, -1 };
#define refL2 2310
#define refL1 1917
#define refC 1679
#define refR1 2276
#define refR2 2249
void setup() {
  oled.textSize(2);
  oled.text(0, 4, "PID");
  oled.textSize(1);
  oled.text(3, 0, "Triamudomsuksa School of the Northeast");
  oled.text(7, 10, "OK to start");
  oled.show();
  waitSW_OK();
  kp = 45;
  ki = 0;
  kd = 0;
  Speed = 50;
  Leftspeed = Speed + 0;
  Rightspeed = Speed + 0;
}
void loop() {

  TracJC();  ///การเดินตามเส้นPID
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
}
void showADC() {  ////ชุดคำสั่งสำหรับวัดค่าแสง
  oled.textSize(1);
  ReadADC();
  oled.clear();
  oled.text(1, 0, "L2=%d  ", L2);
  oled.text(2, 0, "L1=%d  ", L1);
  oled.text(3, 0, "C=%d  ", C);
  oled.text(4, 0, "R1=%d  ", R1);
  oled.text(5, 0, "R2=%d  ", R2);
  oled.show();
  delay(100);
}

void forwardDelay(int Time) {
  fd2(Leftspeed, Rightspeed);
  delay(Time);
}
void BackwardDelay(int Time) {
  bk2(Leftspeed, Rightspeed);
  delay(Time);
}
void TurnLeft() {
  Stop();
  sl(Speed);
  delay(200);
  while (analog(3) < refC) {
  }
  Stop();
}
void TurnRight() {
  Stop();
  sr(Speed);
  delay(200);
  while (analog(3) < refC) {
  }
  Stop();
}
void Uturn() {
  Stop();
  TurnRight();
  TurnRight();

  Stop();
}
void Stop() {
  ao();
  delay(100);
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
void TracJC() {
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
void MoveZ1toZ2() {
  a = PositionX[EndPoint] - PositionX[StartPoint];
  b = PositionY[EndPoint] - PositionY[StartPoint];
  if (abs(a) + abs(b) <= 10) StartMoving();
  else {
    a = PositionX[0] - PositionX[StartPoint];
    b = PositionY[0] - PositionY[StartPoint];
    StartMoving();
    if (TurnType == 1) TurnLeft();
    else TurnRight();
    a = PositionX[EndPoint] - PositionX[0];
    b = PositionY[EndPoint] - PositionY[0];
    StartMoving();
  }
}
void StartMoving() {
  int Axis1, Axis2;
  if (a < 0) {
    Axis1 = a;
    Axis2 = b;
  } else {
    Axis1 = b;
    Axis2 = a;
  }
  for (int i = abs(Axis1); i > 1; i--) {
    TracJC();
  }
  if ((a != 0) && (b != 0)) TracJC();
  if ((a == 0) || (b == 0)) TurnType = 0;
  else if (b > 0) {
    TurnRight();
    TurnType = 1;
  } else {
    TurnLeft();
    TurnType = 2;
  }
  for (int i = abs(Axis2); i > 1; i--) {
    TracJC();
  }
  TracJC();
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
    if (sw_1() == 0) {
      SET();
    }
  }
}

void right() {
  while (1) {
    sr(40);
    if (analog(4) < sang4) {
      break;
    }
  }
  while (1) {
    sr(40);
    if (analog(2) < sang2) {
      break;
    }
  }
}
void left() {
  while (1) {
    sl(40);
    if (analog(1) < sang1) {
      break;
    }
  }
  while (1) {
    sl(40);
    if (analog(3) < sang3) {
      break;
    }
  }
}
void GoBack() {
  SETmotor();
  while (1) {
    if (analog(5) > sang5 && analog(6) > sang6) {
      bk2(motor_Lspeed, motor_Rspeed);
    } else if (analog(5) < sang5 && analog(6) > sang6) {
      tr(40);
    } else if (analog(5) > sang5 && analog(6) < sang6) {
      tl(40);
    } else if (analog(5) < sang5 && analog(6) < sang6) {
      ao();
      break;
    }
  }
  bk2(motor_Lspeed, motor_Rspeed);
  delay(100);
  ao();
}

void GoAway_LEFT() {  ///เดินหน้า(แท็กเส้น)///
  ana();
  SETmotor();
  while (analog(1) < sang2 && analog(2) < sang3) {

    if (analog(1) > sang1 && analog(2) > sang2 && analog(3) > sang3 && analog(4) > sang4) {
      fd2(motor_Lspeed, motor_Rspeed);
    } else if (analog(1) > sang1 && analog(4) < sang4) {
      sr(60);
    } else if (analog(1) < sang1 && analog(4) > sang4) {
      sl(60);
    } else if (analog(2) > sang2 && analog(3) < sang3) {
      sr(40);
    } else if (analog(2) < sang2 && analog(3) > sang3) {
      sl(40);
    }
    fd2(motor_Lspeed, motor_Rspeed);
    sleep(50);
    left();
    break;
  }
}
