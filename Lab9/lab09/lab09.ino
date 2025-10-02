////////////////////////////////16X2LCM 設定////////////////////////////////////////////////////////
#include <LiquidCrystal.h>    // 包含LiquidCrystal.h標頭檔
#include <Stepper.h>
int Step1 = 4;  // 宣告Step1位置4
int Step2 = 5;  // 宣告Step2位置5
int Step3 = 6;  // 宣告Step3位置6
int Step4 = 7;  // 宣告Step4位置7
//#define STEPS 100
//Stepper stepper(STEPS, 4, 5, 6, 7);
int spd;

/*====================LCD腳位宣告====================*/
LiquidCrystal LCD( 20, 19, 18, 14, 15, 16, 17); // 建構LiquidCrystal物件
//                 RS, RW, EN, D4,D5,D6,D7
/*====================LCD腳位宣告====================*/
////////////////////////////////16X2LCM 設定//////////////////////////////////////////////////
//////////////////光敏電阻///////////////////////////
const int Photoresistance = A0; //宣告光敏電阻腳位
int LDR;// 宣告變數
//////////////////光敏電阻////////////////////////////

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);//啟動串列埠，並設定採115200鮑率
  pinMode(Photoresistance, INPUT);//設定PIN腳為輸入端
  /////////// 啟用16_2 LCM/////////
  LCD.begin(16, 2);
  for ( int i = 14; i <= 20; i++) {
    pinMode(i, OUTPUT);
  }
  LCD.setCursor(0, 0); /////先設定Cursor在上行最左邊位置
  /////////// 啟用16_2 LCM/////////

  pinMode(Step1, OUTPUT);   // 　設定Step1為輸出埠
  pinMode(Step2, OUTPUT);   // 　設定Step2為輸出埠
  pinMode(Step3, OUTPUT);   // 　設定Step3為輸出埠
  pinMode(Step4, OUTPUT);   // 　設定Step4為輸出埠
  //  stepper.setSpeed(30);

}

void loop() {
  // put your main code here, to run repeatedly:
  ////////////////////光敏電阻/////////
  LDR = analogRead(Photoresistance);  //讀取括號中Photoresistance的類比訊號值
  LCD.setCursor(0, 1);
  LCD.print(LDR);
  spd = 5000 / LDR;
  digitalWrite(Step1, HIGH);
  digitalWrite(Step2, LOW);
  digitalWrite(Step3, LOW);
  digitalWrite(Step4, LOW);
  delay(spd);

  LDR = analogRead(Photoresistance);  //讀取括號中Photoresistance的類比訊號值
  LCD.setCursor(0, 1);
  LCD.print(LDR);
  spd = 5000 / LDR;
  digitalWrite(Step1, LOW);
  digitalWrite(Step2, HIGH);
  digitalWrite(Step3, LOW);
  digitalWrite(Step4, LOW);
  delay(spd);

  LDR = analogRead(Photoresistance);  //讀取括號中Photoresistance的類比訊號值
  LCD.setCursor(0, 1);
  LCD.print(LDR);
  spd = 5000 / LDR;
  digitalWrite(Step1, LOW);
  digitalWrite(Step2, LOW);
  digitalWrite(Step3, HIGH);
  digitalWrite(Step4, LOW);
  delay(spd);

  LDR = analogRead(Photoresistance);  //讀取括號中Photoresistance的類比訊號值
  LCD.setCursor(0, 1);
  LCD.print(LDR);
  spd = 5000 / LDR;
  digitalWrite(Step1, LOW);
  digitalWrite(Step2, LOW);
  digitalWrite(Step3, LOW);
  digitalWrite(Step4, HIGH);
  delay(spd);

}
