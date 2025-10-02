#include <Keypad.h> //keypad
#include <stdlib.h>
#include <DFRobot_DHT11.h>

unsigned long TIME = 0;
int count = 0;
//////////////////溫溼度感測器///////////////////////////
DFRobot_DHT11 DHT11;  // DFRobot物件
#define DHT11_PIN A0 //宣告溫溼度感測器腳位
int humi = 0, temp = 0;
int DHTD[4] = {0, 0, 0, 0};
//////////////////溫溼度感測器////////////////////////////
char col[] = {47, 49, 51, 53};
char row[] = {38, 40, 42, 44, 46, 48, 50, 52};
char TAB[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99,
              0x92, 0x82, 0xF8, 0x80, 0x90,
              0x88, 0x83, 0xC6, 0xA1, 0x86,
              0x8E,

              0x40, 0x79, 0x24, 0x30, 0x19,
              0x12, 0x02, 0x78, 0x00, 0x10
             };

///////////////// 4x4 keyboard ///////////////////////
const byte ROWS = 4;//four rows
const byte COLS = 4;//four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =       //計算機按鍵設定
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'E', 'F'}
};
byte rowPins[ROWS] = {4, 5, 6, 7};         //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11};        //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);


void setup() {
  Serial.begin(115200);   //通訊鲍率設定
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
char oper = 'Z';    //operator初始為Z(從鍵盤裡沒有的字母挑選)
char customKey;
int pre_temp = 0;   //紀錄前一個溫度值
int pre_humi = 0;   //紀錄前一個濕度值

void loop() {

  customKey = customKeypad.getKey();
  if (customKey) {
    oper = customKey;
    if (oper == '3') {
      count = 0;
      TIME = 0;
    }
  }


  if (oper == '1') {    //按1讀取溫度
    DHT11.read(DHT11_PIN);  //讀A0
    delay(300);
    temp = DHT11.temperature; //溫度
    if (temp != 255) {
      DHTD[0] = temp % 10;    //存temp的個位數
      DHTD[1] = temp / 10;    //存temp的十位數
    } else {        //當DHT11顯示錯誤的值(255)時 就先顯示pre_temp 防止顯示錯誤
      DHTD[0] = pre_temp % 10;    //存pre_temp的個位數
      DHTD[1] = pre_temp / 10;    //存pre_temp的十位數
    }
    Serial.print(temp);
    Serial.print("  ");
    pre_temp = temp;    //紀錄上一個temp
    temp = 0;
  }
  else if (oper == '2') {   //按2讀取濕度
    DHT11.read(DHT11_PIN);  //讀A0
    delay(300);
    humi = DHT11.humidity;  //濕度
    if (humi != 255) {
      DHTD[1] = humi / 10;    //存humi的十位數
      DHTD[0] = humi % 10;    //存humi的個位數
    }else{        //當DHT11顯示錯誤的值(255)時 就先顯示pre_humi 防止顯示錯誤
      DHTD[1] = pre_humi / 10;    //存pre_humi的十位數
      DHTD[0] = pre_humi % 10;    //存pre_humi的個位數
    }
    Serial.print(humi);
    Serial.print("  ");
    pre_humi = humi;    //紀錄上一個humi
    humi = 0;
  }

  // 七段顯示器顯示
  if (oper == '1' || oper == '2') {       //按1顯示溫度 按2顯示濕度
    for (int s = 0; s < 100; s++) {
      char tmpKey = customKeypad.getKey();      //在顯示溫度或濕度的同時也能讀取按鍵
      if (tmpKey && tmpKey != oper) {           //如果要切換模式
        oper = tmpKey;          //更新oper
        count = 0;              //初始化
        TIME = 0;
        break;
      }
      for (int i = 3; i >= 0; i--) {
        for (int k = 0; k < 8 ; k++)
        {
          digitalWrite(row[k], TAB[DHTD[i]] >> k & 0x01);   //顯示DHT[i](溫度或濕度)
        }
        //透過快速開關port來達到可以改變顯示，並看起來恆亮的效果
        digitalWrite(col[i], LOW);
        delay(5);
        digitalWrite(col[i], HIGH);
      }
    }
  } else if (oper == '3' || oper == '4') {        //按3碼表開始 按4碼表結束   //碼表以0.1秒為單位
    if (millis() - TIME >= 100 && oper != '4') {     //如果經過0.1秒且碼表還沒結束
      TIME = millis();
      count++;          //count+0.1秒
    }
    int tmp = count;      //用tmp暫存count來做顯示的處理
    for (int i = 0; i < 4; i++) {
      for (int k = 0; k < 8 ; k++)
      {
        if (i == 1) {       //如果是個位數
          digitalWrite(row[k], TAB[tmp % 10 + 16] >> k & 0x01);     //+16顯示右下角的點點
        } else {
          digitalWrite(row[k], TAB[tmp % 10] >> k & 0x01);      //一般顯示
        }
      }
      //透過快速開關port來達到可以改變顯示，並看起來恆亮的效果
      digitalWrite(col[i], LOW);
      delay(5);
      digitalWrite(col[i], HIGH);
      tmp /= 10;    //處理tmp的下一位數
    }
  }
}
