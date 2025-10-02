/////////16X2LCM 設定/////////////
#include <LiquidCrystal.h>    // 包含LiquidCrystal.h標頭檔
#include "StackList.h"

/*====================LCD腳位宣告====================*/
LiquidCrystal LCD( 20, 19, 18, 14, 15, 16, 17); // 建構LiquidCrystal物件
//                 RS, RW, EN, D4,D5,D6,D7
/*====================LCD腳位宣告====================*/
////////////16X2LCM 設定///////////
#include <Keypad.h>
const byte ROWS = 4;      //four rows
const byte COLS = 4;      //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'+', '-', '*', '/'},
  {'(', ')', 't', 'r'}      //t=postfix, r=prefix
};
byte rowPins[ROWS] = {4, 5, 6, 7}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11}; //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  /////////// 啟用16_2 LCM/////////
  LCD.begin(16, 2);
  for ( int i = 14; i <= 20; i++) {
    pinMode(i, OUTPUT);
  }
  LCD.setCursor(0, 0); /////先設定Cursor在上行最左邊位置
  /////////// 啟用16_2 LCM/////////
}

int ans = 0;

int idx_i = -1;   //input的index
int idx_o = -1;   //output的index
char input[20];   //紀錄input
char output[20];  //紀錄output
char oper = 'Z';    //operator預設為Z
bool zero = false;  //要不要初始化(歸零)
bool s = false;     //switch (prefix to postfix or postfix to prefix)

//計算priority
int pri(char c) {
  if (c == '*' || c == '/') {     //乘除優先度最高
    return 2;
  } else if (c == '+' || c == '-') {    //加減優先度次高
    return 1;
  }
  return 0;       //其餘優先度最低
}

void loop() {
  // put your main code here, to run repeatedly:
  char customKey = customKeypad.getKey();
  if (customKey)
  {
    switch (customKey)
    {
      case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
      case '+': case '-': case '*': case '/': case '(': case ')':
        LCD.print(customKey);       //先在LCD上顯示input
        idx_i++;                        //放入input字元陣列裡
        input[idx_i] = customKey;
        Serial.print(input[idx_i]);
        break;
      case 't': case 'r':       //t=postfix, r=prefix
        if (oper == 'Z') {      //如果沒按過t/r oper就換成t/r
          oper = customKey;
        } else if (oper == customKey) {     //如果t/r連續按兩次 就初始化
          oper = 'Z';
          zero = true;
        } else if (oper != customKey) {     //如果是t切換至r 或r切換至t 就switch
          oper = customKey;
          s = true;
        }
        break;
    }
    if (zero) {     //初始化
      LCD.clear();
      idx_o = -1;
      zero = false;
      idx_i = -1;
      ans = 0;
    }
    if (s) {    //switch
      LCD.clear();
      idx_o = -1;
      s = false;
    }

    if (oper == 't') {  // postfix
      StackList<char> st;
      for (int i = 0; i < idx_i + 1; i++) {
        if (input[i] - '0' >= 0 && input[i] - '0' <= 7) {   //如果input[i]是數字 就直接放進output
          idx_o++;
          output[idx_o] = input[i];
        } else if (input[i] == '(') {     //如果是( 就放進stack(st)
          st.push(input[i]);
        } else if (input[i] == ')') {     //如果是) 就把stack裡面的東西都pop出來放進output裡 直到遇到(
          while (st.peek() != '(') {
            idx_o++;
            output[idx_o] = st.pop();
          }
          st.pop();
        } else {                //如果input[i]是oper
          if (st.isEmpty() || pri(input[i]) > pri(st.peek())) {       //如果input的優先度比stack.top()高 就放入stack
            st.push(input[i]);
          } else {      //否則就拿出來放進output
            idx_o++;
            output[idx_o] = st.pop();
            st.push(input[i]);
          }
        }
      }
      while (!st.isEmpty()) {       //最後 把stack裡的東西都拿出來
        idx_o++;
        output[idx_o] = st.pop();
      }
      LCD.clear();
      //用postfix算出答案
      StackList<int> a;
      for (int i = 0; i < idx_o + 1; i++) {
        if (output[i] - '0' >= 0 && output[i] - '0' <= 7) {     //如果是數字就放進stack(a)裡
          a.push((int)(output[i] - '0'));
        } else {
          char op = output[i];
          int tmp = -1;
          int num1 = a.peek();
          a.pop();
          int num2 = a.peek();
          a.pop();
          if (op == '+') tmp = num1 + num2;         //加
          else if (op == '-') tmp = num2 - num1;    //減
          else if (op == '*') tmp = num1 * num2;    //乘
          else if (op == '/') tmp = num2 / num1;    //除
          a.push(tmp);
          Serial.print(tmp);
        }
        LCD.print(output[i]);         //輸出output到LCD上
      }
      ans = a.pop();
      //把ans轉八進位
      int ans_t = ans;
      StackList<int> tmp;
      if (ans_t == 0) tmp.push(ans_t);
      while (ans_t != 0) {
        tmp.push(ans_t % 8);
        ans_t /= 8;
      }
      //輸出最後答案
      LCD.print('=');
      while (!tmp.isEmpty()) {
        LCD.print(tmp.pop());
      }

    }
    if (oper == 'r') { // prefix
      char rev[20];     //紀錄reverse後的input
      for (int i = idx_i; i >= 0; i--) {      //把input reverse後 把左括弧改右括弧 把右括弧改左括弧 放進rev裡
        rev[idx_i - i] = input[i];
        if (input[i] == '(') {
          rev[idx_i - i] = ')';
        } else if (input[i] == ')') {
          rev[idx_i - i] = '(';
        }
      }
     StackList<char> st;
      for (int i = 0; i < idx_i + 1; i++) {
        if (input[i] - '0' >= 0 && input[i] - '0' <= 7) {   //如果input[i]是數字 就直接放進output
          idx_o++;
          output[idx_o] = input[i];
        } else if (input[i] == '(') {     //如果是( 就放進stack(st)
          st.push(input[i]);
        } else if (input[i] == ')') {     //如果是) 就把stack裡面的東西都pop出來放進output裡 直到遇到(
          while (st.peek() != '(') {
            idx_o++;
            output[idx_o] = st.pop();
          }
          st.pop();
        } else {                //如果input[i]是oper
          if (st.isEmpty() || pri(input[i]) >= pri(st.peek())) {       //如果input的優先度比stack.top()高 就放入stack
            st.push(input[i]);
          } else {      //否則就拿出來放進output
            idx_o++;
            output[idx_o] = st.pop();
            st.push(input[i]);
          }
        }
      }
      while (!st.isEmpty()) {       //最後 把stack裡的東西都拿出來
        idx_o++;
        output[idx_o] = st.pop();
      }
      LCD.clear();
      for (int i = idx_o; i >= 0; i--) {
        LCD.print(output[i]);     //輸出output到LCD上
      }
      //把ans轉八進位
      int ans_t = ans;
      StackList<int> tmp;
      if (ans_t == 0) tmp.push(ans_t);
      while (ans_t != 0) {
        tmp.push(ans_t % 8);
        ans_t /= 8;
      }
      //輸出最後答案
      LCD.print('=');
      while (!tmp.isEmpty()) {
        LCD.print(tmp.pop());
      }
    }
  }
}
