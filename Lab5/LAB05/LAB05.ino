int com[8] = {39, 41, 43, 45, 47, 49, 51, 53};
int r[8] = {36, 34, 32, 30, 28, 26, 24, 22};
int g[8] = {37, 35, 33, 31, 29, 27, 25, 23};
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);                      // 設定Serial Monitor的傳輸鮑率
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

void C(int red) {           //red=1就顯示紅色 red=0顯示綠色
  //顯示出來會左右相反後轉90度                 實際顯示：
  int c[] = {0, 0, 0, 0, 0, 0, 0, 0,      //00000000
             0, 1, 0, 0, 0, 1, 0, 0,      //000***00
             1, 0, 0, 0, 0, 0, 1, 0,      //00*000*0
             1, 0, 0, 0, 0, 0, 1, 0,      //0*000000
             1, 0, 0, 0, 0, 0, 1, 0,      //0*000000
             0, 1, 0, 0, 0, 1, 0, 0,      //0*000000
             0, 0, 1, 1, 1, 0, 0, 0,      //00*000*0
             0, 0, 0, 0, 0, 0, 0, 0       //000***00
            };
  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (c[8 * i + j] == 1) {  //如果是1就亮
        digitalWrite(g[j] - red, LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(g[j] - red, HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }
}

void S(int red) {           //red=1就顯示紅色 red=0顯示綠色
  //顯示出來會左右相反後轉90度                 實際顯示：
  int s[] = {0, 0, 0, 0, 0, 0, 0, 0,      //00000000
             0, 0, 0, 0, 0, 0, 0, 0,      //000**000
             0, 1, 1, 0, 0, 1, 0, 0,      //00*00*00
             1, 0, 0, 1, 0, 0, 1, 0,      //00*00000
             1, 0, 0, 1, 0, 0, 1, 0,      //000**000
             0, 1, 0, 0, 1, 1, 0, 0,      //00000*00
             0, 0, 0, 0, 0, 0, 0, 0,      //00*00*00
             0, 0, 0, 0, 0, 0, 0, 0       //000**000
            };
  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (s[8 * i + j] == 1) {  //如果是1就亮
        digitalWrite(g[j] - red, LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(g[j]- red, HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }
}

void I(int red) {           //red=1就顯示紅色 red=0顯示綠色
  //顯示出來會左右相反後轉90度                 實際顯示：
  int ii[] = {0, 0, 0, 0, 0, 0, 0, 0,     //00000000
              1, 0, 0, 0, 0, 0, 1, 0,     //00*****0
              1, 0, 0, 0, 0, 0, 1, 0,     //0000*000
              1, 1, 1, 1, 1, 1, 1, 0,     //0000*000
              1, 0, 0, 0, 0, 0, 1, 0,     //0000*000
              1, 0, 0, 0, 0, 0, 1, 0,     //0000*000
              0, 0, 0, 0, 0, 0, 0, 0,     //0000*000
              0, 0, 0, 0, 0, 0, 0, 0      //00*****0
             };
  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (ii[8 * i + j] == 1) {  //如果是1就亮
        digitalWrite(g[j] - red, LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(g[j] - red, HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }
}

void E(int red) {           //red=1就顯示紅色 red=0顯示綠色
  //顯示出來會左右相反後轉90度                 實際顯示：
  int e[] = {0, 0, 0, 0, 0, 0, 0, 0,      //00000000
             0, 0, 0, 0, 0, 0, 0, 0,      //00****00
             1, 0, 0, 1, 0, 0, 1, 0,      //00*00000
             1, 0, 0, 1, 0, 0, 1, 0,      //00*00000
             1, 0, 0, 1, 0, 0, 1, 0,      //00****00
             1, 1, 1, 1, 1, 1, 1, 0,      //00*00000
             0, 0, 0, 0, 0, 0, 0, 0,      //00*00000
             0, 0, 0, 0, 0, 0, 0, 0       //00****00
            };
  for (int i = 0; i < 8; i++) {
    //透過快速開關達到視覺暫留的效果
    digitalWrite(com[i], LOW);
    for (int j = 0; j < 8; j++) {
      if (e[8 * i + j] == 1) {  //如果是1就亮
        digitalWrite(g[j] - red, LOW);
        delay(1);    //短暫停留0.001秒後再關，達到視覺暫留效果
        digitalWrite(g[j] - red, HIGH);
      }
    }
    digitalWrite(com[i], HIGH);
  }
}

void loop() {
  //因為我們的函式快速開關com的關係，所以只執行一次函式，就會造成閃爍，看不清楚顯示的字。
  //需要用for迴圈來延長顯示時間
  for(int i = 0; i < 50; i++) C(0);   //綠的C
  for(int i = 0; i < 50; i++) S(0);   //綠的S
  for(int i = 0; i < 50; i++) I(0);   //綠的I
  for(int i = 0; i < 50; i++) E(0);   //綠的E

  for(int i = 0; i < 50; i++) C(1);   //紅的C
  for(int i = 0; i < 50; i++) S(1);   //紅的S
  for(int i = 0; i < 50; i++) I(1);   //紅的I
  for(int i = 0; i < 50; i++) E(1);   //紅的E
}
