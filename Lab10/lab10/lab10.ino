#include <LiquidCrystal.h>    // 包含LiquidCrystal.h標頭檔

//************* ADC1***類比搖桿控制實習*********************
//*動作：使用類比搖桿進行ADC控制，同時在串列監控視窗顯示數值
//*操作：A0~A1~A2-->P45(Y1、X1、K1)上下/左右搖動，在串列監控視窗顯示數值
//***********************************************************
#define  Y1  A0                              // 上下搖動類比輸入腳位
#define  X1  A1                             // 左右搖動類比輸入腳位
#define  K1  A2                             // 左右搖動類比輸入腳位

int Y1_Value;                               // 上下搖動數值
int X1_Value;                               // 左右搖動數值
int K1_Value;                               // 左右搖動數值
int i = 0, j = 0;
LiquidCrystal LCD( 20, 19, 18, 14, 15, 16, 17); // 建構LiquidCrystal物件

/***********************************************************************
      平台的 P26 的C01~C08接 MEGA 的(D 39,41,43,45,47,49,51,53)
 * ***************************************************************************/
int com[8] = {39, 41, 43, 45, 47, 49, 51, 53};
int r[8] = {36, 34, 32, 30, 28, 26, 24, 22};    //red
int g[8] = {37, 35, 33, 31, 29, 27, 25, 23};    //green
//----------------------------------------------------*/

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);                      // 設定Serial Monitor的傳輸鮑率
  randomSeed(analogRead(A4));
  for (int i = 0; i <= 7; i++)
  {
    pinMode(com[i], OUTPUT);
    digitalWrite(com[i], HIGH);
    pinMode(g[i], OUTPUT);
    digitalWrite(g[i], HIGH);
    pinMode(r[i], OUTPUT);
    digitalWrite(r[i], HIGH);
  }
  LCD.begin(16, 2);
  for ( int i = 14; i <= 20; i++) {
    pinMode(i, OUTPUT);
  }
  LCD.setCursor(0, 0); /////先設定Cursor在上行最左邊位置
}

int pos_x = 4;        //綠點預設位置為(4, 4)
int pos_y = 4;
int prev_x = pos_x;   //紀錄上一個位置
int prev_y = pos_y;
int dot_x = random(8);    //紅點位置為隨機
int dot_y = random(8);
int score = 0;    //紀錄得分

void loop() {
  // put your main code here, to run repeatedly:
  Y1_Value = analogRead(Y1);                // 讀入上下搖動類比數值
  X1_Value = analogRead(X1);                // 讀入左右搖動類比數值
  int x = map(X1_Value, 0, 1023, 0, 3);     //使x數值從0~1023等比例轉成0~3
  int y = map(Y1_Value, 0, 1023, 0, 3);     //使y數值從0~1023等比例轉成0~3
  if (pos_x == dot_x && pos_y == dot_y) {   //如果綠點把紅點吃掉 就加一分
    score += 1;
    dot_x = random(8);    //重設紅點位置(隨機)
    dot_y = random(8);
  }
  LCD.setCursor(0, 1);
  LCD.print(score);       //顯示分數在LCD上

  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (i == dot_x && j == dot_y) {  //亮紅點
        digitalWrite(r[j], LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(r[j], HIGH);
      }
      if (i == pos_x && j == pos_y) {  //亮綠點
        digitalWrite(g[j], LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(g[j], HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }

  if (x == 1 && y == 2) { //up
    pos_y += 1;
    pos_y %= 8;     //超出範圍時從另一端回來 形成迴路
  }
  else if (x == 1 && y == 0) {  //down
    pos_y -= 1;
    if (pos_y < 0) pos_y += 8;    //超出範圍時從另一端回來 形成迴路
  }
  else if (x == 0 && y == 1) {  //left
    pos_x += 1;
    pos_x %= 8;   //超出範圍時從另一端回來 形成迴路
  }
  else if (x == 2 && y == 1) {  //right
    pos_x -= 1;
    if (pos_x < 0) pos_x += 8;    //超出範圍時從另一端回來 形成迴路
  }
  
  if (prev_x != pos_x || prev_y != pos_y) {   //如果綠點移動
    prev_x = pos_x;     //更新prev
    prev_y = pos_y;
    for (int k = 0; k < 90; k++) {  // 綠吃紅的瞬間會變成橘色喔
      for (int i = 0; i < 8; i++) {
        //透過快速開關達到視覺暫留的效果
        digitalWrite(com[i], LOW);
        for (int j = 0; j < 8; j++) {
          if (i == dot_x && j == dot_y) {  //亮紅點
            digitalWrite(r[j], LOW);
            delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
            digitalWrite(r[j], HIGH);
          }
          if (i == pos_x && j == pos_y) {  //亮綠點
            digitalWrite(g[j], LOW);
            delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
            digitalWrite(g[j], HIGH);
          }
        }
        digitalWrite(com[i], HIGH);
      }
    }
  }
}
