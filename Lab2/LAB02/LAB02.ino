char col[]={47,49,51,53};                     //七段顯示器的com4~com1
char row[]={38,40,42,44,46,48,50,52};         //七段顯示器的a~g, dp
//char TAB[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x77,0x7c,0x39,0x5e,0x79,0x71}; //共陰
char TAB2[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0x88,0x83,0xC6,0xA1,0x86,0x8E}; //共陽
int count = 0;    //目前顯示的數字
unsigned long time = 0;   //經過時間，單位為0.1秒

void setup() {      
  // put your setup code here, to run once:
  for(int i = 0; i < 4 ; i++)     //把四個port設定為輸出、關掉
   {
    pinMode(col[i],OUTPUT);
    digitalWrite(col[i],HIGH);
   }
  for(int j =0; j < 8; j++)       //把七段顯示器的a~g, dp設定為輸出、關掉
   { 
    pinMode(row[j],OUTPUT);
    digitalWrite(row[j],HIGH);
   }
}

void loop(){
  int j = count;     //用來暫存count，以便處理
  
  for(int i = 0; i < 4; i++){     //i是現在要開關的port
    for(int k = 0; k < 8; k++){     //k是col[i]的a~g, dp, 在col[i]顯示j%10這個數字
      digitalWrite(row[k], TAB2[j%10] >> k & 0x01);   //顯示j%10的一個bit
    }

    //透過快速開關port來達到可以改變顯示，並且看起來恆亮的效果
    digitalWrite(col[i], LOW);  //開啟port，並且顯示j%10
    delay(5);
    digitalWrite(col[i], HIGH); //關閉port，但它會記住現在的數字

    j /= 10;  //進到下一個位數，j的個->十->百->千
    if(millis()-time >= 100){     //如果經過0.1秒
      time = millis();  //更新time
      count++;  //count++代表時間加0.1秒
      if(count > 9599) count = 0; //如果9：59: 9，就歸零，重新再來
      if(count % 1000 == 600){ //如果到60秒，就進位成1分鐘
        count += 400;   //count-600+1000
      }
    }
  }
}
