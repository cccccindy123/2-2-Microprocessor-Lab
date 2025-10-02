#include "pitch.h"
#include <Keypad.h>
#define  pin3  3///buzzer
// notes in the melody:
int melody[] = { NOTE_G4,
                 NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5,
                 NOTE_B5, NOTE_C6, NOTE_D6, NOTE_E6, NOTE_F6, NOTE_G6 ,
                 NOTE_A6, NOTE_B6, NOTE_C7, NOTE_D7, 0
               };
//keypad
const byte ROWS = 4;//four rows
const byte COLS = 4;//four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] =
{ {'0', '1', '2', '3'},
  {'4', '5', '6', '7'},
  {'8', '9', 'A', 'B'},
  {'C', 'D', 'E', 'F'}
};
byte rowPins[ROWS] = {4, 5, 6, 7}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {8, 9, 10, 11}; //connect to the column pinouts of the keypad
//initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void little_star() {      //小星星
  int sing[] = {1, 1, 5, 5, 6, 6, 5,
                4, 4, 3, 3, 2, 2, 1,
                5, 5, 4, 4, 3, 3, 2,
                5, 5, 4, 4, 3, 3, 2,
                1, 1, 5, 5, 6, 6, 5,
                4, 4, 3, 3, 2, 2, 1};
  float beat[] = {1, 1, 1, 1, 1, 1, 2,
                  1, 1, 1, 1, 1, 1, 2,
                  1, 1, 1, 1, 1, 1, 2,
                  1, 1, 1, 1, 1, 1, 2,
                  1, 1, 1, 1, 1, 1, 2,
                  1, 1, 1, 1, 1, 1, 2,
                  };

  for (int i = 0; i < 42; i++) {
    tone(pin3, melody[sing[i]], beat[i] * 300);
    delay(beat[i] * 300);
    delay(5);
  }                
}

void two_tigers() {       ///兩隻老虎
  int sing1[] = {1, 2, 3, 1,
                1, 2, 3, 1,
                3, 4, 5,
                3, 4, 5,
                5, 6, 5, 4, 3, 1,
                5, 6, 5, 4, 3, 1,
                1, 0, 1, 1, 0, 1
               };
  float beat1[] = {1, 1, 1, 1,
                  1, 1, 1, 1,
                  1, 1, 2,
                  1, 1, 2,
                  0.5, 0.5, 0.5, 0.5, 1, 1,
                  0.5, 0.5, 0.5, 0.5, 1, 1,
                  1, 1, 2,
                  1, 1, 2
                 };
  for (int j = 0; j < 32; j++) {
    tone(pin3, melody[sing1[j]], beat1[j] * 300);
    delay(beat1[j] * 300);
    delay(5);
  }
}

void yamaha() {         //森林裡的小矮人(yamaha廣告)
  int sing2[] = {1, 2, 3, 4, 5, 6, 4, 3, 2, 1, 17,
                 5, 4, 3, 5, 4, 3, 2,
                 5, 4, 3, 5, 4, 3, 2,
                 1, 2, 3, 4, 5, 6, 4, 3, 2, 1
                };
  float beat2[] = {1, 1, 1, 1, 2, 1, 1, 2, 2, 2, 2,
                   1.5, 0.5, 1, 1, 1, 1, 2,
                   1.5, 0.5, 1, 1, 1, 1, 2,
                   1, 1, 1, 1, 2, 1, 1, 2, 2, 2
                  };
  for (int i = 0; i < 35; i++) {
    tone(pin3, melody[sing2[i]], beat2[i] * 200);
    delay(beat2[i] * 200);
    delay(5);
  }
}

void forever(){         //永遠同在(千與千尋)
  int sing3[] = {8, 9, 10, 8, 12, 10, 9, 12, 9,
                 8, 6, 10, 8, 7, 6, 7, 8, 9, 5, 8, 9, 10, 11, 11, 10, 9, 8, 9, 8, 9,
                 10, 8, 12, 10, 9, 12, 9, 8, 6, 6, 7, 8, 5, 6, 7, 8, 9, 5, 8, 9, 10,
                 11, 11, 10, 9, 8, 8
                };
  float beat3[] = {0.5, 0.5, 0.5, 0.5, 1.5, 0.5, 1, 1, 1,
                   0.5, 0.5, 1.5, 0.5, 3, 1, 1, 0.5, 0.5, 1, 1, 0.5, 0.5, 1, 0.5, 0.5, 0.5, 0.5, 2, 0.5, 0.5,
                   0.5, 0.5, 1.5, 0.5, 1, 1, 1, 0.5, 0.5, 1, 0.5, 0.5, 3, 1, 1, 0.5, 0.5, 1, 1, 0.5, 0.5,
                   1, 0.5, 0.5, 0.5, 0.5, 5
                  };
  for (int i = 0; i < 57; i++) {
    tone(pin3, melody[sing3[i]], beat3[i] * 400);
    delay(beat3[i] * 400);
    delay(5);
  }
}

char key;
void loop() {
  // put your main code here, to run repeatedly:
  char customKey = customKeypad.getKey();
  if (customKey)
  {
    if (customKey == 'F') {       //enter
      if(key == '0') little_star();
      else if(key == '1') two_tigers();
      else if(key == '2') yamaha();
      else if(key == '3') forever();
    }
    else key = customKey;
  }

}
