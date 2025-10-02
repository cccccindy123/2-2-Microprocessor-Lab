//***************************LED7***********************
// 動作：using LED as the first and second digit and LED1 as the third and forth digit. 
//      To show 0-9999 on the LED, LED1 
// 操作：D0~7連接P32(高態亮LED)
// 高態 1亮 0暗 / 低態 0亮 1暗
byte NUM = 8;   // 宣告使用幾顆 LED
byte LED[] = {22, 24, 26, 28, 30, 32, 34, 36};  // 宣告LED接腳I/O陣列
byte LED1[] = {23, 25, 27, 29, 31, 33, 35, 37};  // 宣告LED接腳I/O陣列
int i; 
int arr[4] = {0};     //儲存轉二進位後的數字

void setup() {
  // put your setup code here, to run once:
  for(i = 0; i < NUM; i++){
    pinMode(LED[i], OUTPUT);  //設定接腳為輸出
    digitalWrite(LED[i], 0);  //令接腳輸出低準位，LED暗
    pinMode(LED1[i], OUTPUT); //設定接腳為輸出
    digitalWrite(LED[i], 1);  //令接腳輸出高準位，LED暗
  }
}

void loop(){
  for(int i = 0; i <= 9999; i++){       //顯示0~9999
    int a = i / 1000;                   //千位數
    int b = i / 100 - a * 10;           //百位數
    int c = i / 10 - a * 100 - b * 10;  //十位數
    int d = i % 10;                     //個位數

    
    toBinary(a);    //千位數轉二進位
    for(int j = 0; j < 4; j++){         
      digitalWrite(LED[4+j], arr[j]);   //把轉換後的數字透過LED燈顯現，0是暗，1是亮(因LED是高態亮)
    }

    toBinary(b);    //百位數轉二進位
    for(int j = 0; j < 4; j++){
      digitalWrite(LED[j], arr[j]);     //把轉換後的數字透過LED燈顯現，0是暗，1是亮(因LED是高態亮)
    }
    
    toBinary(c);    //十位數轉二進位
    for(int j = 0; j < 4; j++){
      digitalWrite(LED1[4+j], !arr[j]);    //把轉換後的數字透過LED燈顯現，0是亮，1是暗(因LED1是低態亮，需要將arr狀態轉換，0變1，1變0)
    }
    
    toBinary(d);    //個位數轉二進位
    for(int j = 0; j < 4; j++){
      digitalWrite(LED1[j], !arr[j]);      //把轉換後的數字透過LED燈顯現，0是亮，1是暗(因LED1是低態亮，需要將arr狀態轉換，0變1，1變0)
    }
    delay(10);      //延遲10毫秒
  }    
}

//把十進位轉成二進位到arr裡的函式
void toBinary(int n){
    for(int i = 0; i < 4; i++){
      arr[i] = n % 2;
      n /= 2;
    }
}
