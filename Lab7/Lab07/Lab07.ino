#include "pitch.h"
#include <Keypad.h>
///////////////////5線式步進馬達設定//////////////////////////////////////////////////
#include <Stepper.h>
int Step1 = 14;  // 宣告Step1位置14
int Step2 = 15;  // 宣告Step2位置15
int Step3 = 16;  // 宣告Step3位置16
int Step4 = 17;  // 宣告Step4位置17
int spd = 3;
///////////////////5線式步進馬達設定/////////////////////////////////////////////////
//keypad
const byte ROWS = 4;                         //four rows
const byte COLS = 4;                         //four columns

//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'E', 'F'}
};

byte rowPins[ROWS] = {4, 5, 6, 7};         //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11};        //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

///// 七段顯示器 /////
char col[] = {47, 49, 51, 53};
char row[] = {38, 40, 42, 44, 46, 48, 50, 52};
char TAB[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99,
              0x92, 0x82, 0xF8, 0x80, 0x90,

              0x88, 0x83, 0xC6, 0xA1, 0x86,
              0x8E
             };

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(Step1, OUTPUT);   // 　設定Step1為輸出埠
  pinMode(Step2, OUTPUT);   // 　設定Step2為輸出埠
  pinMode(Step3, OUTPUT);   // 　設定Step3為輸出埠
  pinMode(Step4, OUTPUT);   // 　設定Step4為輸出埠

  for (int i = 0; i < 4; i++)
  {
    pinMode(col[i], OUTPUT);
    digitalWrite(col[i], HIGH);
  }

  for (int j = 0; j < 8; j++)
  {
    pinMode(row[j], OUTPUT);
    digitalWrite(row[j], HIGH);
  }
}

int now = 1;  // 現在樓層
int dst = 1;  // 目標樓層
char oper = 'B';  // 現在是開門或關門

void loop() {
  digitalWrite(col[0], HIGH);
  for (int k = 0; k < 8 ; k++)
  {
    digitalWrite(row[k], TAB[oper - 'A' + 10] >> k & 0x01);   // 顯示開關門，A是開門，B是關門
  }
  digitalWrite(col[3], LOW);
  delay(5);
  digitalWrite(col[3], HIGH);
  for (int k = 0; k < 8 ; k++)
  {
    digitalWrite(row[k], TAB[now] >> k & 0x01);  //當前樓層now
  }
  digitalWrite(col[0], LOW);
  delay(5);

  char customKey = customKeypad.getKey();
  if (customKey)
  {
    Serial.print(customKey);
    switch (customKey)
    {
      case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9': // 輸入要去的樓層
        if (oper == 'A') {  // 如果開門才能選
          dst = customKey - '0';
        }
        break;
      case 'A': case 'B':
        oper = customKey; // 紀錄現在是開關門
        break;
      default:
        break;
    }
  }
  if (oper == 'B') {  // 如果關門才能開始移動電梯
    if (now - dst < 0) {      //上樓
      int MOVE = dst - now;
      for (int j = 0; j < MOVE; j++) {
        //以4,3,2,1次序輸出HIGH     //逆時針轉
        for (int i = 0; i < 100; i++) {   // 轉100 steps為一層
          // 一相激磁
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, LOW);
          digitalWrite(Step3, LOW);
          digitalWrite(Step4, HIGH);
          delay(spd);
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, LOW);
          digitalWrite(Step3, HIGH);
          digitalWrite(Step4, LOW);
          delay(spd);
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, HIGH);
          digitalWrite(Step3, LOW);
          digitalWrite(Step4, LOW);
          delay(spd);
          digitalWrite(Step1, HIGH);
          digitalWrite(Step2, LOW);
          digitalWrite(Step2, LOW);
          digitalWrite(Step4, LOW);
          delay(spd);
        }
        //顯示現在到樓層，可以邊移動電梯邊顯示
        digitalWrite(col[3], HIGH);
        digitalWrite(col[0], HIGH);
        now++;  // 樓層+1，上樓
        for (int k = 0; k < 8 ; k++)
        {
          digitalWrite(row[k], TAB[now] >> k & 0x01);   //當前樓層now
        }
        digitalWrite(col[0], LOW);
        delay(5);
      }
    }
    else if (now - dst > 0) {     //下樓
      int MOVE = now - dst;
      for (int j = 0; j < MOVE; j++) {
        //以1,2,3,4次序輸出HIGH  //順時針轉
        for (int i = 0; i < 100; i++) {   // 轉100 steps為一層
          // 一相激磁
          digitalWrite(Step1, HIGH);
          digitalWrite(Step2, LOW);
          digitalWrite(Step3, LOW);
          digitalWrite(Step4, LOW);
          delay(spd);
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, HIGH);
          digitalWrite(Step3, LOW);
          digitalWrite(Step4, LOW);
          delay(spd);
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, LOW);
          digitalWrite(Step3, HIGH);
          digitalWrite(Step4, LOW);
          delay(spd);
          digitalWrite(Step1, LOW);
          digitalWrite(Step2, LOW);
          digitalWrite(Step3, LOW);
          digitalWrite(Step4, HIGH);
          delay(spd);
        }
        //顯示現在到樓層，可以邊移動電梯邊顯示
        digitalWrite(col[3], HIGH);
        digitalWrite(col[0], HIGH);
        now--;  // 樓層-1，下樓
        for (int k = 0; k < 8 ; k++)
        {
          digitalWrite(row[k], TAB[now] >> k & 0x01);   //當前樓層now
        }
        digitalWrite(col[0], LOW);
        delay(5);
      }
    }
  }
}
