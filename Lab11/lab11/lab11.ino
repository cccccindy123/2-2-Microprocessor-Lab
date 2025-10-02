#include <LiquidCrystal.h>    // 包含LiquidCrystal.h標頭檔
#include <Keypad.h>
#include <IRremote.h>

// LCD
LiquidCrystal LCD( 20, 19, 18, 14, 15, 16, 17); // 建構LiquidCrystal物件

// keyboard
const byte ROWS = 4;      //four rows
const byte COLS = 4;      //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'E', 'F'}      //t=postfix, r=prefix
};
byte rowPins[ROWS] = {4, 5, 6, 7}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11}; //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// IR
//設定紅外線接收頭的PIN腳
int SEND_PIN = 3;
int RECV_PIN = 2;
IRsend irsend(SEND_PIN);
IRrecv irrecv(RECV_PIN);

//接收訊號後會把結果存在results
decode_results results;

void setup()
{
  Serial.begin(9600);

  // LCD
  LCD.begin(16, 2);
  for ( int i = 14; i <= 20; i++) {
    pinMode(i, OUTPUT);
  }
  LCD.setCursor(0, 0); /////先設定Cursor在上行最左邊位置

  // IR
  Serial.println("Enabling IRin");
  irrecv.enableIRIn(); // 開始接收訊號！
  Serial.println("Enabled IRin");
}

void loop() {
  char customKey = customKeypad.getKey();
  if (customKey) {
    switch (customKey) {
      case '0':
        irsend.sendSony(0x9B0982, 24);
        break;
      case '1':
        irsend.sendSony(0xFF38C7, 24);
        break;
      case '2':
        irsend.sendSony(0x2BA1BC, 24);
        break;
      case '3':
        irsend.sendSony(0x8D8DBE, 24);
        break;
      case '4':
        irsend.sendSony(0x753146, 24);
        break;
      case '5':
        irsend.sendSony(0xC17C80, 24);
        break;
      case '6':
        irsend.sendSony(0x14A9A3, 24);
        break;
      case '7':
        irsend.sendSony(0xB2E85B, 24);
        break;
      case '8':
        irsend.sendSony(0x352DAF, 24);
        break;
      case '9':
        irsend.sendSony(0xCB3C92, 24);
        break;
      case 'A':
        irsend.sendSony(0x6D2151, 24);
        break;
      case 'B':
        irsend.sendSony(0xF0A666, 24);
        break;
      case 'C':
        irsend.sendSony(0xF6C8E0, 24);
        break;
      case 'D':
        irsend.sendSony(0xF7B51C, 24);
        break;
      case 'E':
        irsend.sendSony(0x1A63AC, 24);
        break;
      case 'F':
        irsend.sendSony(0xAC01F4, 24);
        break;
      default:
        irsend.sendSony(0x000000, 24);
        break;
    }
  }

  if (irrecv.decode(&results)) {
    Serial.println(results.value, HEX); //接收訊號，以16進位型式輸出到監控視窗

    LCD.clear();
    if (results.value == 0x9B0982) {
      LCD.print("No Matter What");
    } else if (results.value == 0xFF38C7) {
      LCD.print("Heal The World");
    } else if (results.value == 0x2BA1BC) {
      LCD.print("There You'll Be");
    } else if (results.value == 0x8D8DBE) {
      LCD.print("Tell Me Why");
    } else if (results.value == 0x753146) {
      LCD.print("Over The Rainbow");
    } else if (results.value == 0xC17C80) {
      LCD.print("When You Believe");
    } else if (results.value == 0x14A9A3) {
      LCD.print("Hero");
    } else if (results.value == 0xB2E85B) {
      LCD.print("We Are The World");
    } else if (results.value == 0x352DAF) {
      LCD.print("I Have Nothing");
    } else if (results.value == 0xCB3C92) {
      LCD.print("Only Love");
    } else if (results.value == 0x6D2151) {
      LCD.print("A Little Love");
    } else if (results.value == 0xF0A666) {
      LCD.print("Sound of Silence");
    } else if (results.value == 0xF6C8E0) {
      LCD.print("You Raise Me Up");
    } else if (results.value == 0xF7B51C) {
      LCD.print("I swear");
    } else if (results.value == 0x1A63AC) {
      LCD.print("Unchained Melody");
    } else if (results.value == 0xAC01F4) {
      LCD.print("Let it go");
    } else if (results.value == 0x000000) {
      LCD.print("error");
    }
    //如果按下遙控器的特定鍵，就顯示訊息！

    irrecv.resume(); // 接著接收下一個訊號
  }
  delay(100);
}
