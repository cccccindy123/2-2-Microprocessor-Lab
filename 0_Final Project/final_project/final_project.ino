#include <LiquidCrystal.h>    // 包含LiquidCrystal.h標頭檔

//************* ADC1***類比搖桿控制實習*********************
//*動作：使用類比搖桿進行ADC控制，同時在串列監控視窗顯示數值
//*操作：A0~A1~A2-->P45(Y1、X1、K1)上下/左右搖動，在串列監控視窗顯示數值
//***********************************************************
#define  Y1  A0                              // 上下搖動類比輸入腳位
#define  X1  A1                             // 左右搖動類比輸入腳位

int Y1_Value;                               // 上下搖動數值
int X1_Value;                               // 左右搖動數值
LiquidCrystal LCD( 20, 19, 18, 14, 15, 16, 17); // 建構LiquidCrystal物件

/***********************************************************************
      平台的 P26 的C01~C08接 MEGA 的(D 39,41,43,45,47,49,51,53)
 * ***************************************************************************/
int com[8] = {39, 41, 43, 45, 47, 49, 51, 53};
int r[8] = {36, 34, 32, 30, 28, 26, 24, 22};    //red
int g[8] = {37, 35, 33, 31, 29, 27, 25, 23};    //green
//----------------------------------------------------*/

#include <Keypad.h>
const byte ROWS = 4;      //four rows
const byte COLS = 4;      //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'E', 'F'}      //t=postfix, r=prefix
};
// 1~8 the number of apples
// A = slow; B = fast
// D = Life mode
// C = easy cheat mode; E = enter; F = finish
byte rowPins[ROWS] = {4, 5, 6, 7}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11}; //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

unsigned long time = 0;   //經過時間，單位為0.1秒

int apple = 1;        //蘋果初始值為1
int pos_x = 4;        //綠點預設位置為(4, 0)
int pos_y = 0;
int prev_x = pos_x;   //紀錄上一個位置
int prev_y = pos_y;
int dot_x[8];     //記錄每一顆蘋果的x座標
int dot_y[8];     //記錄每一顆蘋果的y座標
int score = 0;    //紀錄得分
int spd = 500;    //當前速度

bool start = false;     //遊戲是否開始
bool cheat = false;     //開外掛模式是否啟動
int life = -1;      //生命值 預設-1
int sensitive = 75;     //調整移動靈敏度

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
  LCD.print("Apple Game");

}

void loop() {
  // put your main code here, to run repeatedly:
  char customKey = customKeypad.getKey();
  if (customKey) {
    if (customKey >= '1' && customKey <= '8') {
      apple = customKey - '0';    //按1~8設定蘋果數量
      LCD.clear();
      LCD.print("Apple = ");    //顯示蘋果數量在LCD上
      LCD.print(apple);
      if (!cheat) sensitive = 75 - 5 * apple;
      if (life != -1) life = apple;     //如果life模式啟動 生命值=蘋果數量
    }
    if(customKey == 'A'){     //按A蘋果掉落速度變慢
      if(spd > 200){
        spd -= 100;
      }
      LCD.clear();
      LCD.print("Speed = ");    //顯示當前速度(200~1000)
      LCD.print(spd);
    }
    if(customKey == 'B'){     //按B蘋果掉落速度變快
      if(spd < 1000){
        spd += 100;
      }  
      LCD.clear();
      LCD.print("Speed = ");    //顯示當前速度(200~1000)
      LCD.print(spd);
    }
    if (customKey == 'C') {     //按C開關開掛模式
      LCD.clear();
      LCD.print("EASY CHEAT: ");      //顯示開掛模式是否開啟
      if (!cheat) {     //如果開掛模式關閉 就打開
        cheat = true;
        sensitive = 1;      //靈敏度設1(最敏感)
        LCD.print("on");
      }
      else {        //如果開掛模式開啟 就關閉
        cheat = false;
        sensitive = 75 - 5 * apple;   //調整靈敏度
        LCD.print("off");
      }
    }
    if (customKey == 'D') {     //按D開關life模式
      if (life == -1) {     //如果life模式關閉 就打開
        life = apple;       //life值=蘋果數量
        LCD.clear();
        LCD.print("LIFE: on");    //顯示life模式開啟
      }
      else {      //如果life模式開啟 就關閉
        life = -1;    //life值改回預設值-1
        LCD.clear();
        LCD.print("LIFE: off");   //顯示life模式關閉
      }
    }
    if (customKey == 'E') {     //按E表示Enter 遊戲開始
      start = true;
      LCD.clear();
      LCD.print("GAME START");
      score = 0;
      int times[5] = {0};
      for (int i = 0; i < apple; i++) {     //隨機生成每個apple的初始位置
        dot_x[i] = random(8);
        dot_y[i] = random(apple+2) + 8;
        times[dot_y[i]] += 1;
        if (times[dot_y[i]] > 3) {      //每行最多3顆蘋果 如果超過3顆 就把現在這顆移至下一行
          dot_y[i] += 1;
        }
      }
      delay(1000);
      LCD.clear();
    }
    if (customKey == 'F') {     //按F表示Finish 遊戲結束
      start = false;
      LCD.clear();
      LCD.print("GAME END");       //遊戲結束
      LCD.setCursor(0, 1);
      LCD.print("Score = ");    //顯示分數在LCD上
      LCD.print(score);
      delay(3000);
      LCD.setCursor(0, 0);
      LCD.print("Apple Game");      //回到主畫面
    }
  }

  if (start) {
    X1_Value = analogRead(X1);                // 讀入左右搖動類比數值
    Y1_Value = analogRead(Y1);                // 讀入上下搖動類比數值
    int x = map(X1_Value, 0, 1023, 0, 3);     //使x數值從0~1023等比例轉成0~3
    int y = map(Y1_Value, 0, 1023, 0, 3);     //使y數值從0~1023等比例轉成0~3
    for (int i = 0; i < apple; i++) {
      if ((pos_x == dot_x[i] && pos_y == dot_y[i]) || dot_y[i] == -1) {       //如果籃子接住蘋果 或蘋果掉在地上(沒接到)
        if (dot_y[i] != -1) {     //如果籃子接住蘋果 就加一分
          score += 1;
        } else {      //如果沒接到蘋果
          if (life > 0) life -= 1;    //在life模式的話 life就-1
          if (life == 0) {    //如果life歸零
            life -= 1;
            start = false;    //遊戲結束
            LCD.clear();
            LCD.print("GAME OVER");   //顯示遊戲結束
            LCD.setCursor(0, 1);
            LCD.print("Score = ");    //顯示分數在LCD上
            LCD.print(score);
            delay(3000);
            LCD.setCursor(0, 0);
            LCD.print("Apple Game");    //回到主畫面
          }
        }
        dot_x[i] = random(8);    //重設蘋果位置(隨機)
        dot_y[i] = random(3) + 8;
      }
    }
    if (life >= 0) {    //如果還有life就顯示life值
      LCD.setCursor(0, 0);
      LCD.print("Life = ");
      LCD.print(life);
    }
    LCD.setCursor(0, 1);
    LCD.print("Score = ");
    LCD.print(score);       //顯示分數在LCD上

    for (int i = 0; i < 8; i++) {
      //透過快速開關達到視覺暫留的效果
      digitalWrite(com[i], LOW);
      for (int j = 0; j < 8; j++) {
        for (int k = 0; k < apple; k++) {
          if (i == dot_x[k] && j == dot_y[k]) {  //亮紅點
            digitalWrite(r[j], LOW);
            delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
            digitalWrite(r[j], HIGH);
          }
        }
        if (i == pos_x && j == pos_y) {  //亮綠點
          digitalWrite(g[j], LOW);
          delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
          digitalWrite(g[j], HIGH);
        }
      }
      digitalWrite(com[i], HIGH);
    }

    if (x == 0 && y == 1) {  //left
      pos_x += 1;
      pos_x %= 8;   //超出範圍時從另一端回來 形成迴路
    }
    else if (x == 2 && y == 1) {  //right
      pos_x -= 1;
      if (pos_x < 0) pos_x += 8;    //超出範圍時從另一端回來 形成迴路
    }

    if (millis() - time >= 1200 - spd) {      //蘋果掉落速度
      time = millis();
      for (int i = 0; i < apple; i++) dot_y[i] -= 1;
    }
    if (prev_x != pos_x || prev_y != pos_y) {   //如果綠點移動
      prev_x = pos_x;     //更新prev
      prev_y = pos_y;
      for (int k = 0; k < sensitive; k++) {  // 綠吃紅的瞬間會變成橘色喔
        for (int i = 0; i < 8; i++) {
          //透過快速開關達到視覺暫留的效果
          digitalWrite(com[i], LOW);
          for (int j = 0; j < 8; j++) {
            for (int l = 0; l < apple; l++) {
              if (i == dot_x[l] && j == dot_y[l]) {  //亮紅點
                digitalWrite(r[j], LOW);
                delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
                digitalWrite(r[j], HIGH);
              }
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
}
