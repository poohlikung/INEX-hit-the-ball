#include <ipst.h>	// ATX2 Board
#define sang1 354
#define sang2 428
#define sang3 452
#define sang4 452
#define sang5 200
#define sang6 257
int L, R, L1, R1,BL,BR, G, D, s0, s1, s2, s3, s4, gp0, val = 0,  x, c, v, j; ///ประกาศตัวแปร///
int speedrun, motor_Lspeed, motor_Rspeed;
void setup() {
Serial.begin(9600);
}

void loop() {
  ana();
  Serial.println(L); delay(30);
}
void ana() {                                         ///บอกที่อยู่เซนเซอร์///
  L = digitalRead(1);
  L1 = digitalRead(2);
  R = digitalRead(3);
  R1 = digitalRead(4);
  BL = digitalRead(5);
  BR = digitalRead(6);
}
void menu() {                                   ///เข้าหน้าเมนู(หน้าหลัก)///
  setTextSize(2);
  setTextColor(GLCD_GREEN);
  glcd(1, 1, "INEX");
  setTextColor(GLCD_YELLOW);
  glcd(1, 5, "TUNE");
  setTextColor(GLCD_WHITE);
  while (1) {
    x = map(knob(), 80, 1023, 0, 101);
    setTextSize(6);
    glcd(1, 1, "%d ", x);
    setTextSize(2);
    speedrun = x;
    if (sw_ok() == 0)
    {
      while (true);
      GoAway(); GoAway();       ///A///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///B///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///C///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///D///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///E///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///F///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///G///
      GoBack(); right();
      GoAway_LEFT(); GoAway();  ///H///
      GoBack(); left();
      GoAway(); left(); GoAway();
      left();                    ///Checkpoint///
    }
    if (sw_1() == 0)
    {
      SET();
    }
  }
}

void SETmotor() {
  motor_Lspeed = x - 0;
  motor_Rspeed = x - 0;

}

void SET()            ///
{
  glcdClear();
  sleep(500);
  while (1) {
    setTextSize(1);
    x = map(knob(), 80, 1023, 0, 3);
    if (x > 1)  {
      glcd(0, 1, "Analog ");
    }
    if (x < 2)  {
      glcd(0, 1, "Servo  ");
    }

    if (in(2) == (0))
    {
      if (x > 1)
      {
        while (1) {
          ana();
          glcd(2, 1, "A1= %d  ", analog(1));
          glcd(3, 1, "A2= %d  ", analog(2));
          glcd(4, 1, "A3= %d  ", analog(3));
          glcd(5, 1, "A4= %d  ", analog(4));
          glcd(6, 1, "  B1= %d  ", analog(5));
          glcd(7, 1, "  B2= %d  ", analog(6));
        }
      }
      if (x < 2)
      {
        while (1) {
          x = knob(180); //map(knob(),80,1023,0,179);
          servo(1, x);
          glcd(4, 1, "SV1= %d  ", x);
        }
      }
    }
  }
}
void GoAway() {                                      ///เดินหน้า(แท็กเส้น)///
  ana();
  SETmotor();
  while (analog(2) < sang2 && analog(3) < sang3) {

    if (analog(1) > sang1 && analog(2) > sang2 && analog(3) > sang3 && analog(4) > sang4) {
      fd2(motor_Lspeed, motor_Rspeed);
    }
    else if (analog(1) > sang1 && analog(4) < sang4) {
      sr(60);
    }
    else if (analog(1) < sang1 && analog(4) > sang4) {
      sl(60);
    }
    else if (analog(2) > sang2 && analog(3) < sang3) {
      sr(40);
    }
    else if (analog(2) < sang2 && analog(3) > sang3) {
      sl(40);
    }
    ao(); sleep(50);
    break;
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
    }
    else if (analog(5) < sang5 && analog(6) > sang6) {
      tr(40);
    }
    else if (analog(5) > sang5 && analog(6) < sang6) {
      tl(40);
    }
    else if (analog(5) < sang5 && analog(6) < sang6) {
      ao(); break;
    }
  }
  bk2(motor_Lspeed, motor_Rspeed); delay(100); ao();
}

void GoAway_LEFT() {                                      ///เดินหน้า(แท็กเส้น)///
  ana();
  SETmotor();
  while (analog(1) < sang2 && analog(2) < sang3) {

    if (analog(1) > sang1 && analog(2) > sang2 && analog(3) > sang3 && analog(4) > sang4) {
      fd2(motor_Lspeed, motor_Rspeed);
    }
    else if (analog(1) > sang1 && analog(4) < sang4) {
      sr(60);
    }
    else if (analog(1) < sang1 && analog(4) > sang4) {
      sl(60);
    }
    else if (analog(2) > sang2 && analog(3) < sang3) {
      sr(40);
    }
    else if (analog(2) < sang2 && analog(3) > sang3) {
      sl(40);
    }
    fd2(motor_Lspeed, motor_Rspeed); sleep(50); left();
    break;
  }
}
