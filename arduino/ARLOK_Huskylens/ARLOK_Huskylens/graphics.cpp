#include "settings.h"
#include "images.h"

void drawStartupScreen()
  {
  // Firmware version
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor((DISPLAY_W-strlen_P(FW_VERSION)*12)/2,8);
  display.print((const __FlashStringHelper*)FW_VERSION);
  display.display();
  delay(500);
  // Clear display
  display.clearDisplay();
  display.display();
  // Logo fade in
  logoDissolve(arlokLogo,128,25,true);
  // Show logo
  delay(LOGO_TIME_MS);
  // Logo fade out
  logoDissolve(arlokLogo,128,25,false);
  // Clear display
  display.clearDisplay();
  display.display();
  } // \startupScreen

// for showing a centered message on one or two lines using the big font
void drawMessage(const __FlashStringHelper *first,const __FlashStringHelper *second,bool reverse)
  {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextWrap(false);
  if(reverse)
    {
    display.fillScreen(SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    }
  else
    {
    display.setTextColor(SSD1306_WHITE);
    }
  int x1=(DISPLAY_W-(int)strlen_P((PGM_P)first)*12)/2;
  if(second)
    {
    int x2=(DISPLAY_W-(int)strlen_P((PGM_P)second)*12)/2;
    display.setCursor(x1,0);
    display.print(first);
    display.setCursor(x2,16);
    display.print(second);
    }
  else
    {
    display.setCursor(x1,(DISPLAY_H-16)/2);
    display.print(first);
    }
  display.display();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(true);
  } // \drawMessage

// config page

// Servo neutral point adjustment page
void drawServoCenterPage(uint8_t page, uint16_t pos, bool reverse)
  {
  display.clearDisplay();
  display.setTextWrap(false);
  // Reverse header
  display.fillRect(0,0,DISPLAY_W,8,SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);
  uint16_t savedValue=page==0?servoL_center:servoR_center;
  uint8_t titleLen=page==0?17:18;
  display.setCursor((DISPLAY_W-titleLen*6)/2,0);
  if(page==0)
    display.print(F("LEFT MOTOR ["));
  else
    display.print(F("RIGHT MOTOR ["));
  display.print(savedValue);
  display.print(']');
  display.setTextColor(SSD1306_WHITE);
  // Current trimmer value
  display.setTextSize(2);
  display.setCursor(2,9);
  display.setTextColor(reverse?SSD1306_BLACK:SSD1306_WHITE,reverse?SSD1306_WHITE:SSD1306_BLACK);
  display.print(pos);
  display.setTextColor(SSD1306_WHITE);
  // Graduated scale
  const int scaleLeft=62;
  const int scaleRight=124;
  const int scaleY=17;
  display.drawFastHLine(scaleLeft,scaleY,scaleRight-scaleLeft+1,SSD1306_WHITE);
  for(uint8_t i=0; i<9; i++)
    {
    int x=map(i,0,8,scaleLeft,scaleRight);
    int h=(i==4)?11:((i%2==0)?7:3);
    display.drawFastVLine(x,scaleY-h/2,h,SSD1306_WHITE);
    }
  // Trimmer position indicator
  int marker=map(pos,SERVO_CENTER_MIN,SERVO_CENTER_MAX,scaleLeft,scaleRight);
  marker=constrain(marker,scaleLeft,scaleRight);
  display.fillRect(marker-1,12,3,11,SSD1306_WHITE);
  } // \drawServoCenterPage

// Servo balance adjustment page
void drawServoBalancePage(int16_t bal, bool reverse)
  {
  display.clearDisplay();
  display.setTextWrap(false);
  // Reverse header
  display.fillRect(0,0,DISPLAY_W,8,SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);
  // Saved balance value
  uint8_t digits=1;
  int value=abs(servo_balance);
  while(value>=10)
    {
    value/=10;
    digits++;
    }
  uint8_t titleLen=17+digits+(servo_balance<0?1:0);
  display.setCursor((DISPLAY_W-titleLen*6)/2,0);
  display.print(F("SERVO BALANCE ["));
  display.print(servo_balance);
  display.print(']');
  display.setTextColor(SSD1306_WHITE);
  // Current balance value
  display.setTextSize(2);
  display.setCursor(2,9);
  display.setTextColor(reverse?SSD1306_BLACK:SSD1306_WHITE,reverse?SSD1306_WHITE:SSD1306_BLACK);
  if (bal>0) display.print('+');
  display.print(bal);
  display.setTextColor(SSD1306_WHITE);
  // Balance graduated scale
  const int scaleLeft=62;
  const int scaleRight=124;
  const int scaleY=17;
  display.drawFastHLine(scaleLeft,scaleY,scaleRight-scaleLeft+1,SSD1306_WHITE);
  for(int i=-BALANCE_LIMIT; i<=BALANCE_LIMIT; i+=BALANCE_TICK_STEP)
    {
    int x=map(i,-BALANCE_LIMIT,BALANCE_LIMIT,scaleLeft,scaleRight);
    int h=(i==0)?11:7;
    display.drawFastVLine(x,scaleY-h/2,h,SSD1306_WHITE);
    }
  // Current balance indicator
  int marker=map(bal,-BALANCE_LIMIT,BALANCE_LIMIT,scaleLeft,scaleRight);
  marker=constrain(marker,scaleLeft,scaleRight);
  display.fillRect(marker-1,11,3,11,SSD1306_WHITE);
  } // \drawServoBalancePage

// Configuration exit page
void drawConfigExitPage()
  {
  display.clearDisplay();
  display.setTextWrap(false);
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor((DISPLAY_W-6*12)/2,4);
  display.print(F("EXIT ?"));
  } // \drawConfigExitPage

void drawConfigFooter(uint8_t page)
  {
  display.setTextSize(1);
  display.setCursor(0,24);
  display.setTextColor(SSD1306_BLACK,SSD1306_WHITE);
  display.print(F("P1"));
  display.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
  if(page==3)
    display.print(F(":Yes"));
  else
    display.print(F(":Save"));

  display.setCursor(72,24);
  display.setTextColor(SSD1306_BLACK,SSD1306_WHITE);
  display.print(F("P2"));
  display.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
  if(page==3)
    display.print(F(":No"));
  else
    display.print(F(":Next"));

  display.display();
  } // \drawConfigFooter

// greatest common divisor using Euclide algorithm
uint16_t gcd(uint16_t a, uint16_t b)
  {
  while(b!=0)
    {
    uint16_t t=b;
    b=a%b;
    a=t;
    }
  return a;
  }

void logoDissolve(const uint8_t *bitmap, uint8_t width, uint8_t height, bool fadeIn)
  {
  if(width==0 || height==0 || width>DISPLAY_W || height>DISPLAY_H) return;
  int offsetX=(DISPLAY_W-width)/2;
  int offsetY=(DISPLAY_H-height)/2;
  uint8_t bytesPerRow=(width+7)/8;
  uint16_t totalPixels=(uint16_t)width*height;
  uint16_t multiplier=2053;
  // Find a multiplier coprime with totalPixels
  while(gcd(multiplier,totalPixels)!=1) multiplier+=2;
  for(uint16_t i=0; i<totalPixels; i++)
    {
    uint16_t pixel=(i*(uint32_t)multiplier+137)%totalPixels;
    uint8_t x=pixel%width;
    uint8_t y=pixel/width;
    uint8_t data=pgm_read_byte(&bitmap[y*bytesPerRow+x/8]);
    if(data & (0x80>>(x%8)))
      {
      display.drawPixel(x+offsetX,y+offsetY,fadeIn?SSD1306_WHITE:SSD1306_BLACK);
      }
    if((i%width)==width-1 || i==totalPixels-1)
      {
      display.display();
      delay(10);
      }
    }
  }

// HuskyLens dashboard with X/Y/W/H and recognition status.
void drawHuskyDashboard(const __FlashStringHelper *status,int x,int y,int width,int height,bool valid,bool force)
  {
  static unsigned long lastDisplay=0;
  if(!force && millis()-lastDisplay<HL_DISPLAY_MS) return;
  lastDisplay=millis();
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextWrap(false);
  display.fillRect(0,0,DISPLAY_W,8,SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(0,0);
  display.print(F("HUSKYLENS ARLOK"));
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,8);
  display.print(status);
  display.setCursor(0,16);
  if(valid)
    {
    display.print(F("X:"));
    display.print(x);
    display.setCursor(66,16);
    display.print(F("W:"));
    display.print(width);
    display.setCursor(0,24);
    display.print(F("Y:"));
    display.print(y);
    display.setCursor(66,24);
    display.print(F("H:"));
    display.print(height);
    }
  else
    {
    display.print(F("X:---"));
    display.setCursor(66,16);
    display.print(F("W:---"));
    display.setCursor(0,24);
    display.print(F("Y:---"));
    display.setCursor(66,24);
    display.print(F("H:---"));
    }
  display.display();
  } // \drawHuskyDashboard
