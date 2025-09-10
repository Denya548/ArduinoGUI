#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h> // library required for IIC communication

#include <math.h>

using namespace std;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE); // initialization for the used OLED display

const unsigned char player [] PROGMEM = {
	0xFF, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0xFF
};

const int dirNum = 5;
int dirs[dirNum];

int currentLine = 0;
int currentDeep = 0;
char cursor[2] = "<";

long int currentPath = 4;

void setup() {
  dirs[0] = 1;
    dirs[1] = 11;
      dirs[2] = 111;
  dirs[3] = 2;
  dirs[4] = 3;

  u8g2.begin(); // start the u8g2 library

  pinMode(3, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);

  Serial.begin(9600);
}

bool flag = false;
bool flag2 = false;
void loop() {
  if(analogRead(A0) > 350 && flag){
    currentLine++;
    if(currentLine > 2){
      currentLine = 0;
    }
    flag = false;
  }
  if(analogRead(A0) < 300 && flag){
    currentLine--;
    if(currentLine < 0){
      currentLine = 2;
    }
    flag = false;
  }
  if(analogRead(A0) < 350 && analogRead(A0) > 300){
    flag = true;
  }
  //-----------------
  if(analogRead(A1) > 500 && flag2){
    currentDeep++;
    flag2 = false;
    currentPath = (currentPath * 10) + currentLine;
  }
  if(analogRead(A1) < 100 && flag2){
    currentDeep--;
    if(currentDeep < 0){
      currentDeep = 0;
    }
    else{
      currentPath = currentPath / 10;
    }
    flag2 = false;
  }
  if(analogRead(A1) < 500 && analogRead(A1) > 100){
    flag2 = true;
  }
  //0 -- 333 -- 670;

  u8g2.clearBuffer();					// clear the internal memory
  u8g2.setFont(u8g2_font_ncenB08_tr); 
  u8g2.drawStr(100, 16 * (currentLine + 2) - 5, cursor);
  u8g2.drawStr(0, 16 - 5, String(currentPath).c_str());

  for(int i = 0; i < dirNum; i++){
    if(dirs[i] < pow(10, (currentDeep + 1)) && dirs[i] >= pow(10, (currentDeep)) && dirs[i] % 10 == 1){
      u8g2.drawStr(0, 32 - 5, String(dirs[i]).c_str());
    }
    if(dirs[i] < pow(10, (currentDeep + 1)) && dirs[i] >= pow(10, (currentDeep)) && dirs[i] % 10 == 2){
      u8g2.drawStr(0, 48 - 5, String(dirs[i]).c_str());
    }
    if(dirs[i] < pow(10, (currentDeep + 1)) && dirs[i] >= pow(10, (currentDeep)) && dirs[i] % 10 == 3){
      u8g2.drawStr(0, 64 - 5, String(dirs[i]).c_str());
    }
  }
  u8g2.sendBuffer();					// transfer internal memory to the display
}
