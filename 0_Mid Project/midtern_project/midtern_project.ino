// 倒計時器
// 預計: 暫停功能

#include <Keypad.h> //keypad
#include <stdlib.h>
#include "pitch.h"  //buzzer
#define  pin3  3///buzzer

// 七段顯示器
char col[] = {47, 49, 51, 53};                      //七段顯示器的com4~com1
char row[] = {38, 40, 42, 44, 46, 48, 50, 52};      //七段顯示器的a~g, dp
char TAB[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8,
              0x80, 0x90, 0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E,
              0xBF,                                                         //負號：TAB[16]
              0x40, 0x79, 0x44, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10    //有顯示右下角的點點：TAB[17]~TAB[26]
             };

// 鍵盤
const byte ROWS = 4;//four rows
const byte COLS = 4;//four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =       //計算機按鍵設定，D = Delete, B = Switch, R = Reset, F = Enter
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'R', 'F'}
};
byte rowPins[ROWS] = {4, 5, 6, 7};         //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11};        //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// 蜂鳴器
int melody[] = { NOTE_G4,
                 NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5,
                 NOTE_B5, NOTE_C6, NOTE_D6, NOTE_E6, NOTE_F6, NOTE_G6 ,
                 NOTE_A6, NOTE_B6, NOTE_C7, NOTE_D7, 0
               };

// Dot matrix
int com[8] = {21, 20, 19, 18, 17, 16, 15, 14};
int r[8] = {36, 34, 32, 30, 28, 26, 24, 22};
int g[8] = {37, 35, 33, 31, 29, 27, 25, 23};


void setup() {
  // put your setup code here, to run once:
  // 七段顯示器
  Serial.begin(115200); //通訊鲍率設定
  for (int i = 0; i < 4 ; i++)    //把四個port設定為輸出、關掉
  {
    pinMode(col[i], OUTPUT);
    digitalWrite(col[i], HIGH);
  }
  for (int j = 0; j < 8; j++)     //把七段顯示器的a~g, dp設定為輸出、關掉
  {
    pinMode(row[j], OUTPUT);
    digitalWrite(row[j], HIGH);
  }

  // dot matrix
  Serial.begin(9600); //通訊鲍率設定
  for (int i = 0; i <= 7; i++)
  {
    pinMode(com[i], OUTPUT);
    digitalWrite(com[i], HIGH);
    pinMode(g[i], OUTPUT);
    digitalWrite(g[i], HIGH);
    pinMode(r[i], OUTPUT);
    digitalWrite(r[i], HIGH);
  }
}

void heart(int red) {           //red=1就顯示紅色 red=0顯示綠色
  //顯示出來會左右相反後轉90度                實際顯示：
  int c[] = {0, 0, 0, 1, 1, 1, 0, 0,      //0 0 0 0 0 0 0 0
             0, 0, 1, 1, 1, 1, 1, 0,      //0 * * 0 0 * * 0
             0, 1, 1, 1, 1, 1, 1, 0,      //* * * * * * * *
             1, 1, 1, 1, 1, 1, 0, 0,      //* * * * * * * *
             1, 1, 1, 1, 1, 1, 0, 0,      //* * * * * * * *
             0, 1, 1, 1, 1, 1, 1, 0,      //0 * * * * * * 0
             0, 0, 1, 1, 1, 1, 1, 0,      //0 0 * * * * 0 0
             0, 0, 0, 1, 1, 1, 0, 0       //0 0 0 * * 0 0 0
            };    //40個1
  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (c[8 * i + j] == 1) {     //如果是1就亮
        digitalWrite(g[j] - red, LOW);
        delayMicroseconds(100);    //短暫停留0.0001秒後再關，達到視覺暫留效果
        digitalWrite(g[j] - red, HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }
  //每個1會花費0.001秒
  //執行一次heart()需要40 * 0.0001 = 0.004秒 = 4毫秒
}

void yamaha() {         //森林裡的小矮人(yamaha廣告)
  int sing[] = {1, 2, 3, 4, 5, 6, 4, 3, 2, 1, 17,
                 5, 4, 3, 5, 4, 3, 2,
                 5, 4, 3, 5, 4, 3, 2,
                 1, 2, 3, 4, 5, 6, 4, 3, 2, 1
                };
  float beat[] = {1, 1, 1, 1, 2, 1, 1, 2, 2, 2, 2,
                   1.5, 0.5, 1, 1, 1, 1, 2,
                   1.5, 0.5, 1, 1, 1, 1, 2,
                   1, 1, 1, 1, 2, 1, 1, 2, 2, 2
                  };
  for (int i = 0; i < 35; i++) {
    tone(pin3, melody[sing[i]], beat[i] * 200);
    //使用time-sharing達成讓蜂鳴器跟dot matrix同時運作
    int tmp = beat[i] * 200 / 4;      //一拍要200毫秒 一個heart()要4毫秒
    for(int i = 0; i < tmp; i++){
      heart(1);
    }
  }
}


int MIN = 0;    //輸入的分鐘數
int SEC = 0;    //輸入的秒數
unsigned long TIME = 0;   //經過時間，單位為1秒
int curr = 0;       //curr=當前輸入的數字
char oper = 'Z';    //operator初始為Z(從鍵盤裡沒有的字母挑選)

void loop() {
  char customKey = customKeypad.getKey();     //取得按下的按鍵
  if (customKey)
  {
    int del = 0;
    for (int i = 0; i < 4; i++)       //把七段顯示器的四個port都打開
    {
      digitalWrite(col[i], LOW);
    }
    switch (customKey)
    {
      case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':     //如果現在按下的按鍵是數字
        curr = customKey - '0';          //轉換為int儲存在curr裡
        break;
      case 'B': case 'F':   //如果現在按下的按鍵是switch or enter
        oper = customKey;               //儲存在oper裡
        curr = 0;                       //不是數字所以curr設為0
        break;
      case 'D':       //Delete刪除建
        if(oper == 'Z'){
          MIN /= 10;
        }else if(oper == 'B'){
          SEC /= 10;  
        }
        del = 1;
        break;
      case 'R':     //Reset所有值
        oper = 'Z';
        MIN = 0;
        SEC = 0;
        curr = 0;
        for (int k = 0; k < 8 ; k++)      //顯示0000
        {
          digitalWrite(row[k], TAB[0] >> k & 0x01);
        }
        break;
      default:
        break;
    }
    if(del == 0){
      if (oper == 'Z' && MIN * 10 + curr <= 59) MIN = MIN * 10 + curr;            //如果還沒按下switch 代表現在是第一個數字；如果當前按下的數字會使MIN > 59就不給按
      else if (oper == 'B' && SEC * 10 + curr <= 59) {
        SEC = SEC * 10 + curr;       //已經按下switch則為第二個數字；如果當前按下的數字會使SEC > 59就不給按
      }
    }else del = 0;
  }

  //顯示
  int s, m;          //暫存現在顯示的數字
  s = SEC;           //如果還已經按下switch 代表是第二個數字(秒) 把SEC的值存進s裡
  m = MIN;           //如果還沒按下switch 代表是第一個數字(分鐘) 把MIN的值存進m裡

  for (int i = 0; i < 2; i++) {
    for (int k = 0; k < 8; k++) {
      digitalWrite(row[k], TAB[s % 10] >> k & 0x01);
    }
    digitalWrite(col[i], LOW);
    delay(5);
    digitalWrite(col[i], HIGH);
    s /= 10;    //處理s下一位數
  }
  for (int i = 2; i < 4; i++) {
    for (int k = 0; k < 8; k++) {
      if (i == 3) digitalWrite(row[k], TAB[m % 10 + 17] >> k & 0x01);      //第三個數字就要顯示點點
      else digitalWrite(row[k], TAB[m % 10] >> k & 0x01);     //顯示m的最後一位
    }
    //透過快速開關port來達到可以改變顯示，並看起來恆亮的效果
    digitalWrite(col[i], LOW);
    delay(5);
    digitalWrite(col[i], HIGH);
    m /= 10;    //處理m的下一位數
  }

  if (oper == 'F') {      //如果按下enter
    int num = MIN * 100 + SEC;
    while (num >= 0) {
      int cnt = num;     //用來暫存num，以便處理
      for (int i = 0; i < 4; i++) {   //i是現在要開關的port
        for (int k = 0; k < 8; k++) {   //k是col[i]的a~g, dp, 在col[i]顯示cnt%10這個數字
          if (i == 3) digitalWrite(row[k], TAB[cnt % 10 + 17] >> k & 0x01);      //第三個數字就要顯示點點
          else digitalWrite(row[k], TAB[cnt % 10] >> k & 0x01);     //顯示cnt的最後一位
        }

        //透過快速開關port來達到可以改變顯示，並且看起來恆亮的效果
        digitalWrite(col[i], LOW);  //開啟port，並且顯示cnt%10
        delay(5);
        digitalWrite(col[i], HIGH); //關閉port，但它會記住現在的數字

        cnt /= 10;  //進到下一個位數，cnt的個->十
        if (millis() - TIME >= 1000) {      //如果經過1秒
          TIME = millis();  //更新time
          if (num == 0) {   //如果num = 0，就歸零，並播放yamaha音樂跟顯示紅色愛心
            yamaha();
          }
          if (num % 100 == 0) {   //如果到60秒，就進位成1分鐘
            num -= 40;
          }
          num--;  //num--代表時間減1秒
        }
      }
    }
    //初始化數值
    oper = 'Z';
    MIN = 0;
    SEC = 0;
    curr = 0;
    for (int k = 0; k < 8 ; k++)      //顯示0000
    {
      digitalWrite(row[k], TAB[0] >> k & 0x01);
    }
  }
}
