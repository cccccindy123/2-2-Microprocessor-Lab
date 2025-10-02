#include <Keypad.h> //keypad
#include <stdlib.h>
const byte ROWS = 4;//four rows
const byte COLS = 4;//four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =       //計算機按鍵設定，R = Reset
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', '+', '-'},
  {'*', '/', '=', 'R'}
};
byte rowPins[ROWS] = {4, 5, 6, 7};         //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11};        //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);
//////////////////////////// 7段顯示器 設定部分 /////////////////////////////////////////////////////
char col[] = {47, 49, 51, 53};
char row[] = {38, 40, 42, 44, 46, 48, 50, 52};
char TAB[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8,
              0x80, 0x90, 0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E,
              0xBF,                                                         //負號：TAB[16]
              0x40, 0x79, 0x44, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10    //有顯示右下角的點點：TAB[17]~TAB[26]
             };
////////////////////////////// 7段顯示器 設定部分 ////////////////////////////////////////

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); //通訊鲍率設定
  ///////////////7段顯示器 設定部分//////////////////////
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
  ////////////////7段顯示器 設定部分/////////////////////////////////////
}

int a = 0, b = 0, num = 0;     //a=第一個要運算的數字 b=第二個要運算的數字 num=現在輸入的數字
float ans = 0;      //儲存運算後的答案
char oper = 'Z';    //operator初始為Z(從鍵盤裡沒有的字母挑選)
int divi = 0;       //這次操作是否為除法，1=是 0=否

void loop() {
  // put your main code here, to run repeatedly:
  char customKey = customKeypad.getKey();     //取得按下的按鍵
  if (customKey)
  {
    for (int i = 0; i < 4; i++)       //把七段顯示器的四個port都打開
    {
      digitalWrite(col[i], LOW);
    }
    switch (customKey)
    {
      case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':     //如果現在按下的按鍵是數字
        num = customKey - '0';          //轉換為int儲存在num裡
        break;
      case '+': case '-': case '*': case '/':   //如果現在按下的按鍵是運算符號
        oper = customKey;               //儲存在oper裡
        num = 0;                        //不是數字所以num設為0
        break;
      case '=':
        if (oper == '+') ans = a + b;           //如果運算符號為'+' ans = a + b
        else if (oper == '-') ans = a - b;      //如果運算符號為'-' ans = a - b
        else if (oper == '*') ans = a * b;      //如果運算符號為'*' ans = a * b
        else if (oper == '/') {                 //如果運算符號為'/' ans = a / b
          ans = (float)a / (float)b;
          divi = 1;                             //現在是除法所以divi設為1
        }
        oper = '=';
        break;
      case 'R':     //Reset所有值
        oper = 'Z';
        a = 0;
        b = 0;
        ans = 0;
        divi = 0;
        num = 0;
        for (int k = 0; k < 8 ; k++)      //顯示0000
        {
          digitalWrite(row[k], TAB[0] >> k & 0x01);
        }
        break;
    }
    if (oper == 'Z' && a * 10 + num <= 99) a = a * 10 + num;            //如果還沒按下運算符號 代表現在是第一個數字；如果當前按下的數字會使a >= 99就不給按
    else if (oper != 'Z' && b * 10 + num <= 99) b = b * 10 + num;       //已經按下運算符號則為第二個數字；如果當前按下的數字會使b >= 99就不給按
  }

  //顯示
  int j;          //暫存現在顯示的數字
  int minus = 0;        //是否為負數 1=是 0=不是
  if (oper == 'Z') j = a;       //如果還沒按下運算符號 代表是第一個數字 把a的值存進j裡
  else if (oper == '=') {       //如果oper = '='就輸出答案
    if (divi == 1) {      //如果是除法，四捨五入到小數點第二位再做顯示
      j = ans * 1000;
      if (j % 10 > 4) j += 10;
      j /= 10;
    }
    else {                //如果不是除法 j = ans
      j = ans;
    }
    if (j < 0) {          //如果是負數 先存為正數再對負號做處理
      j *= -1;
      minus = 1;
    }
  }
  else j = b;                 //如果還已經按下運算符號 代表是第二個數字 把b的值存進j裡

  for (int i = 0; i < 4; i++) {
    for (int k = 0; k < 8; k++) {
      if (minus && j == 0) {          //如果是負數 且j已經處理完
        digitalWrite(row[k], TAB[16] >> k & 0x01);      //顯示負號(TAB[16])
      }
      else {              //如果是正數
        if (divi == 1 && i == 3) digitalWrite(row[k], TAB[j % 10 + 17] >> k & 0x01);      //如果是除法 第三個數字就要顯示點點
        else digitalWrite(row[k], TAB[j % 10] >> k & 0x01);     //顯示j的最後一位
      }
    }
    //透過快速開關port來達到可以改變顯示，並看起來恆亮的效果    
    digitalWrite(col[i], LOW);
    delay(5);
    digitalWrite(col[i], HIGH);
    j /= 10;    //處理j的下一位數
  }
}
