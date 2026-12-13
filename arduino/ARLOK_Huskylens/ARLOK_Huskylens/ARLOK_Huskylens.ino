/*
 * ARLOK
 * Educational Robot based on Arduino UNO
 * (c)2020-2026 Giovanni Bernardo (https://www.settorezero.com)
 * 
 * HUSKYLENS
 *
 * https://www.github.com/settorezero/arlok
 * 
 *
 * LICENSE
 * Attribution-NonCommercial-ShareAlike 4.0 International 
 * (CC BY-NC-SA 4.0)
 * 
 * This is a human-readable summary of (and not a substitute for) the license:
 * You are free to:
 * 
 * SHARE - copy and redistribute the material in any medium or format
 * ADAPT -  remix, transform, and build upon the material
 * The licensor cannot revoke these freedoms as long as you follow the license terms.
 * Under the following terms:
 * ATTRIBUTION -  You must give appropriate credit, provide a link to the license, 
 * and indicate if changes were made. You may do so in any reasonable manner, 
 * but not in any way that suggests the licensor endorses you or your use.
 * NON COMMERCIAL -  You may not use the material for commercial purposes.
 * SHARE ALIKE -  If you remix, transform, or build upon the material,
 * you must distribute your contributions under the same license as the original.
 * NO ADDITIONAL RESTRICTIONS - You may not apply legal terms or technological 
 * measures that legally restrict others from doing anything the license permits.
 * 
 * Warranties
 * The Licensor offers the Licensed Material as-is and as-available, and makes
 * no representations or warranties of any kind concerning the Licensed Material, 
 * whether express, implied, statutory, or other. This includes, without limitation, 
 * warranties of title, merchantability, fitness for a particular purpose, 
 * non-infringement, absence of latent or other defects, accuracy, or the presence
 * or absence of errors, whether or not known or discoverable. Where disclaimers 
 * of warranties are not allowed in full or in part, this disclaimer may not apply to You.
 * 
 * Please read the Full License text at the following link:
 * https://creativecommons.org/licenses/by-nc-sa/4.0/legalcode
 *  
 * Libraries: HUSKYLENS, Adafruit GFX, Adafruit SSD1306, ServoTimer2.
 */

#define ARLOK_DEFINE_GLOBALS
#include "settings.h"
#undef ARLOK_DEFINE_GLOBALS
#include "HUSKYLENS.h"

HUSKYLENS huskylens;

// Read 16-bit value Big Endian from eeprom from addr
uint16_t readWordBE(uint8_t addr) 
  {
  return (uint16_t(EEPROM.read(addr)) << 8) | EEPROM.read(addr+1);
  }

// Save 16-bit value Big Endian to eeprom at addr
void saveWordBE(uint8_t addr,uint16_t value) 
  {
  EEPROM.update(addr,uint8_t(value >> 8));
  EEPROM.update(addr+1,uint8_t(value));
  }

// Load calibration values from eeprom
void loadCalibration() 
  {
  uint16_t lv=readWordBE(servoL_eeprom);
  uint16_t rv=readWordBE(servoR_eeprom);
  int16_t bl=(int16_t)readWordBE(servo_balance_eeprom);
  if(lv >= SERVO_CENTER_MIN && lv <= SERVO_CENTER_MAX) servoL_center=lv;
  if(rv >= SERVO_CENTER_MIN && rv <= SERVO_CENTER_MAX) servoR_center=rv;
  if(bl >= -BALANCE_LIMIT && bl <= BALANCE_LIMIT) servo_balance=bl;
  }

// set servomotors to microseconds value considering right servo is inverted
void writeMotors(int l, int r) 
  {
  actualL = constrain(l,-1000,1000);
  actualR = constrain(r,-1000,1000);
  MotorL.write(constrain((long)servoL_center + actualL, 500L, 2500L));
  MotorR.write(constrain((long)servoR_center - actualR, 500L, 2500L));
  }

// create acceleraion ramp value
int rampValue(int current, int target) 
  {
  if(current<target) return min(current+MOTOR_RAMP_STEP,target);
  if(current>target) return max(current-MOTOR_RAMP_STEP,target);
  return current;
  }

void rampMotors(int l, int r, bool balanced)
  {
  l=constrain(l,-1000,1000);
  r=constrain(r,-1000,1000);
  // apply the balance correction
  if(balanced)
  {
  #ifdef ENABLE_PROPORTIONAL_BALANCE_CORRECTION
  if(CONFIG_BALANCE_SPEED>0)
    {
    if(l>0 && servo_balance>0)
      {
      long correction=(long)servo_balance*(l-CONFIG_BALANCE_SPEED)/CONFIG_BALANCE_SPEED;
      correction=servo_balance+correction*CONFIG_BALANCE_GAIN/100;
      l=max(0L,(long)l-correction);
      }
    if(r>0 && servo_balance<0)
      {
      long correction=(long)servo_balance*(r-CONFIG_BALANCE_SPEED)/CONFIG_BALANCE_SPEED;
      correction=servo_balance+correction*CONFIG_BALANCE_GAIN/100;
      r=max(0L,(long)r+correction);
      }
    }
  #else
  if(l>0 && servo_balance>0)
    l=max(0,l-servo_balance);
  if(r>0 && servo_balance<0)
    r=max(0,r+servo_balance);
  #endif
  } // balance
  unsigned long now=millis();
  if((actualL>0 && l<0) || (actualL<0 && l>0) || (actualR>0 && r<0) || (actualR<0 && r>0))
    motorReversing=true;
  if(motorNeutralHold)
    {
    if(now-motorNeutralSince<MOTOR_NEUTRAL_MS) return;
    motorNeutralHold=false;
    }
  if(now-motorLastStep<MOTOR_RAMP_MS) return;
  motorLastStep=now;
  bool wasMoving=actualL!=0 || actualR!=0;
  if(motorReversing)
    {
    l=0;
    r=0;
    }
  writeMotors(rampValue(actualL,l),rampValue(actualR,r));
  if(actualL==0 && actualR==0 && (wasMoving || motorReversing))
    {
    motorReversing=false;
    motorNeutralHold=true;
    motorNeutralSince=now;
    }
  } // \rampMotors


void emergencyStop() 
  {
  bool wasMoving = actualL!=0 || actualR!=0;
  writeMotors(0,0);
  motorReversing=false;
  motorLastStep=millis();
  if(wasMoving) 
    {
    motorNeutralHold=true;
    motorNeutralSince=motorLastStep;
    }
  }

void move_stop(unsigned long ms)
  {
  while(actualL!=0 || actualR!=0)
    {
    rampMotors(0,0,false);
    delay(1);
    }
  unsigned long start=millis();
  while(millis()-start<ms)
    {
    delay(1);
    }
  } // \moveStop

// two oveloads for move_forward
void move_forward(int speed) // same speed for both servos
  {
  rampMotors(speed,speed);
  }
void move_forward(int speedL, int speedR) // different speeds
  {
  rampMotors(speedL,speedR);
  }

// make a movement for ms milliseconds
void timedMove(int l, int r, unsigned long ms)
  {
  unsigned long start=millis();
  while(millis()-start<ms)
    {
    rampMotors(l,r,false);
    delay(1);
    }
  } // \timedMove

void move_backward(unsigned long ms) 
  {
  timedMove(-MANEUVER_SPEED, -MANEUVER_SPEED, ms);
  }

void move_right(unsigned long ms) 
  {
  timedMove(MANEUVER_SPEED, -MANEUVER_SPEED, ms);
  }

void move_left(unsigned long ms) 
  {
  timedMove(-MANEUVER_SPEED, MANEUVER_SPEED, ms);
  }

// check if button on 'pin' is pressed
bool pressed(uint8_t pin) 
  {
  if(digitalRead(pin) != LOW) return false;
  delay(25);
  return digitalRead(pin) == LOW;
  }

// check if button on 'pin' is released
void waitRelease(uint8_t pin) 
  {
  do 
    {
    while(digitalRead(pin)==LOW) delay(1);
    delay(25);
    } while(digitalRead(pin)==LOW);
  }

void configMenu() 
  {
  uint8_t page=0;
  display.setTextSize(2);
  display.setTextWrap(false);
  display.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
  drawMessage(F("Entering"),F("Setup"));
  delay(1000);
  for(;;) 
    {
    const int adc = analogRead(A0);
    uint16_t pos = SERVO_CENTER_MIN + (adc * (long)(SERVO_CENTER_MAX-SERVO_CENTER_MIN) + 511L)/1023L;
    int16_t bal = BALANCE_LIMIT - (adc * (2L*BALANCE_LIMIT) + 511L) / 1023L;
    // Quantize balance adjustment
    bal=bal>=0 ? ((bal+BALANCE_STEP/2)/BALANCE_STEP)*BALANCE_STEP : ((bal-BALANCE_STEP/2)/BALANCE_STEP)*BALANCE_STEP;
    // draw pages
    if(page==0 || page==1)
      drawServoCenterPage(page,pos);
    else if(page==2)
      drawServoBalancePage(bal);
    else
      drawConfigExitPage();
    // pages 0 and 1 : servos neutral point
    if(page==0 || page==1)
      {
      if(page==0) 
        {
        MotorL.write(pos);
        MotorR.write(servoR_center);
        } 
      else 
        {
        MotorL.write(servoL_center);
        MotorR.write(pos);
        }
      } 
    // page 2: balance between servos
    else if(page==2)
      {
      // how balance works
      // balance value is expressed as uSeconds 
      // a positive value will favor the right motor decreasing the speed of the left motor (positive value subtracted from left motor)
      // a negative value will favor the left motor decreasing the speed of the right motor (negative value added to right motor)
      // if arlok tends going to the right during a straight movement, this means right servo has less speed than left servo
      // so you'll give a positive adjustement that will decrease the speed of the left motor
      int targetL=CONFIG_BALANCE_SPEED;
      int targetR=CONFIG_BALANCE_SPEED;
      if(bal>0)
        targetL=max(0,targetL-bal);
      else if(bal<0)
        targetR=max(0,targetR+bal);
      rampMotors(targetL,targetR,false);
      } 
    // last page: exit
    else 
      {
      emergencyStop();
      }
    // footer showing P1 and P2
    drawConfigFooter(page);
    // check P1: save to eeprom or exit if last page
    if(pressed(P1))
      {
      emergencyStop();
      waitRelease(P1);

      if(page==0)
        {
        servoL_center=pos;
        saveWordBE(servoL_eeprom,pos);
        drawServoCenterPage(page,pos,true);
        }
      else if(page==1)
        {
        servoR_center=pos;
        saveWordBE(servoR_eeprom,pos);
        drawServoCenterPage(page,pos,true);
        }
      else if(page==2)
        {
        servo_balance=bal;
        saveWordBE(servo_balance_eeprom,(uint16_t)bal);
        drawServoBalancePage(bal,true);
        }
      else
        {
        emergencyStop();
        return;
        }
      drawConfigFooter(page);
      delay(CONFIG_SAVE_FLASH_MS);
      }
    // check P2: next page
    else if(pressed(P2)) 
      {
      waitRelease(P2);
      emergencyStop();
      page=(page+1)%4;
      }
    }
  } // \configMenu

void sound(uint8_t duration, uint16_t pulse) 
  {
  uint8_t i=duration;
  while(i--) 
    {
    #ifdef buzzer
    digitalWrite(buzzer, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(buzzer, LOW);
    delayMicroseconds(pulse);
    #endif
    }
  }

// Return the configured object name from flash memory for the OLED.
const __FlashStringHelper *hlObjectName(int id)
  {
  switch(id)
    {
    case 1: return F(HL_ID1_NAME);
    #if HL_LEARNED_COUNT>=2
    case 2: return F(HL_ID2_NAME);
    #endif
    #if HL_LEARNED_COUNT>=3
    case 3: return F(HL_ID3_NAME);
    #endif
    #if HL_LEARNED_COUNT>=4
    case 4: return F(HL_ID4_NAME);
    #endif
    #if HL_LEARNED_COUNT>=5
    case 5: return F(HL_ID5_NAME);
    #endif
    default: return F("UNEXPECTED ID");
    }
  }

void setup()
  {
  pinMode(P1,INPUT_PULLUP);
  pinMode(P2,INPUT_PULLUP);
  delay(5);
  #ifdef ENABLE_CONFIG_MENU
  bool configRequested=pressed(P1);
  #endif
  // Sonar is not used by the original HuskyLens tracking algorithm.
  pinMode(trigPin,OUTPUT);
  digitalWrite(trigPin,LOW);
  pinMode(echoPin,INPUT);
  pinMode(buzzer,OUTPUT);
  digitalWrite(buzzer,LOW);
  loadCalibration();
  MotorL.attach(MotorLPin);
  MotorR.attach(MotorRPin);
  emergencyStop();
  Serial.begin(HL_BAUDRATE);
  Wire.begin();
  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C))
    {
    emergencyStop();
    while(true)
      {
      sound();
      delay(500);
      }
    }
  #ifdef ENABLE_STARTUP_SCREEN
  drawStartupScreen();
  #endif
  #ifdef ENABLE_CONFIG_MENU
  if(configRequested || pressed(P1))
    {
    waitRelease(P1);
    configMenu();
    }
  #endif
  waitRelease(P1);
  waitRelease(P2);
  emergencyStop();
  drawMessage(F("HuskyLens"),F("Connecting"));
  while(!huskylens.begin(Wire))
    {
    emergencyStop();
    drawMessage(F("Check"),F("Protocol"));
    delay(HL_RETRY_MS);
    }
   delay(500);

  #ifdef ENABLE_HL_CUSTOM_NAMES
  huskylens.setCustomName(HL_ID1_NAME,1);
  #if HL_LEARNED_COUNT>=2
  huskylens.setCustomName(HL_ID2_NAME,2);
  #endif
  #if HL_LEARNED_COUNT>=3
  huskylens.setCustomName(HL_ID3_NAME,3);
  #endif
  #if HL_LEARNED_COUNT>=4
  huskylens.setCustomName(HL_ID4_NAME,4);
  #endif
  #if HL_LEARNED_COUNT>=5
  huskylens.setCustomName(HL_ID5_NAME,5);
  #endif
  #endif

  drawMessage(F("HuskyLens"),F("Ready"));
  delay(1000);
  } // \setup

void loop()
  {
  #ifdef ENABLE_HL_TEMPORAL_FILTER
  static bool tracking=false;
  static bool targetLost=false;
  static uint8_t recognitionCount=0;
  static unsigned long lastSeen=0;
  static int lastX=0,lastY=0,lastWidth=0,lastHeight=0;
  static int lostL=0,lostR=0;
  #endif
  #ifdef ENABLE_HL_POSITION_FILTER
  static bool filterReady=false;
  static long filteredX=0,filteredY=0,filteredWidth=0,filteredHeight=0;
  #endif

  // Read all blocks; any learned non-target ID takes priority.
  const __FlashStringHelper *fault=nullptr;
  bool found=false,targetFound=false,stopFound=false;
  HUSKYLENSResult selected;
  if(!huskylens.request())
    fault=F("CHECK PROTOCOL");
  else if(!huskylens.isLearned())
    fault=F("NOT LEARNED");
  else
    {
    while(huskylens.available())
      {
      HUSKYLENSResult result=huskylens.read();
      if(result.command!=COMMAND_RETURN_BLOCK) continue;
      bool isStop=result.ID>0 && result.ID!=HL_FOLLOW_ID;
      if(!found || (!stopFound && isStop) || (!stopFound && !targetFound && result.ID==HL_FOLLOW_ID))
        {
        selected=result;
        found=true;
        targetFound=result.ID==HL_FOLLOW_ID;
        stopFound=isStop;
        }
      }
    }

  // A communication fault or learned non-target ID bypasses all filters.
  if(fault || stopFound)
    {
    #ifdef ENABLE_HL_TEMPORAL_FILTER
    tracking=false;
    targetLost=false;
    recognitionCount=0;
    #endif
    #ifdef ENABLE_HL_POSITION_FILTER
    filterReady=false;
    #endif
    emergencyStop();
    if(fault)
      drawHuskyDashboard(fault,0,0,0,0,false);
    else
      drawHuskyDashboard(hlObjectName(selected.ID),selected.xCenter,selected.yCenter,selected.width,selected.height,true);
    return;
    }

  #ifdef ENABLE_HL_TEMPORAL_FILTER
  unsigned long now=millis();
  unsigned long elapsed=now-lastSeen;
  // Expire tracking even if the next successful request finds the target.
  if(tracking && elapsed>=HL_LOST_TIMEOUT_MS)
    {
    tracking=false;
    targetLost=false;
    recognitionCount=0;
    emergencyStop();
    #ifdef ENABLE_HL_POSITION_FILTER
    filterReady=false;
    #endif
    }
  #endif

  if(!targetFound)
    {
    #ifdef ENABLE_HL_TEMPORAL_FILTER
    recognitionCount=0;
    if(tracking)
      {
      // Freeze the actual motor commands at the first missed detection.
      // Never accelerate blindly or apply the balance correction twice.
      if(!targetLost)
        {
        lostL=actualL;
        lostR=actualR;
        targetLost=true;
        }
      #ifdef ENABLE_HL_LOST_SLOWDOWN
      long remaining=(long)(HL_LOST_TIMEOUT_MS-elapsed);
      rampMotors((long)lostL*remaining/(long)HL_LOST_TIMEOUT_MS,(long)lostR*remaining/(long)HL_LOST_TIMEOUT_MS,false);
      #else
      rampMotors(lostL,lostR,false);
      #endif
      drawHuskyDashboard(hlObjectName(HL_FOLLOW_ID),lastX,lastY,lastWidth,lastHeight,true);
      return;
      }
    #endif
    #ifdef ENABLE_HL_POSITION_FILTER
    filterReady=false;
    #endif
    emergencyStop();
    if(found)
      drawHuskyDashboard(F("WHO IS THIS DUDE?"),selected.xCenter,selected.yCenter,selected.width,selected.height,true);
    else
      drawHuskyDashboard(F("NO OBJECT DETECTED"),0,0,0,0,false);
    return;
    }

  int x=selected.xCenter;
  int y=selected.yCenter;
  int width=selected.width;
  int height=selected.height;
  #ifdef ENABLE_HL_TEMPORAL_FILTER
  if(!tracking)
    {
    if(++recognitionCount<HL_RECOGNITION_COUNT)
      {
      emergencyStop();
      drawHuskyDashboard(F("ACQUIRING..."),x,y,width,height,true);
      return;
      }
    tracking=true;
    }
  lastSeen=now;
  targetLost=false;
  #endif

  #ifdef ENABLE_HL_POSITION_FILTER
  // Fixed-point EMA: 4 fractional bits avoid integer truncation dead zones.
  if(!filterReady)
    {
    filteredX=(long)x*16;
    filteredY=(long)y*16;
    filteredWidth=(long)width*16;
    filteredHeight=(long)height*16;
    filterReady=true;
    }
  else
    {
    filteredX=(filteredX*HL_FILTER_WEIGHT+(long)x*16)/(HL_FILTER_WEIGHT+1);
    filteredY=(filteredY*HL_FILTER_WEIGHT+(long)y*16)/(HL_FILTER_WEIGHT+1);
    filteredWidth=(filteredWidth*HL_FILTER_WEIGHT+(long)width*16)/(HL_FILTER_WEIGHT+1);
    filteredHeight=(filteredHeight*HL_FILTER_WEIGHT+(long)height*16)/(HL_FILTER_WEIGHT+1);
    }
  x=(filteredX+8)/16;
  y=(filteredY+8)/16;
  width=(filteredWidth+8)/16;
  height=(filteredHeight+8)/16;
  #endif

  #ifdef ENABLE_HL_TEMPORAL_FILTER
  lastX=x;
  lastY=y;
  lastWidth=width;
  lastHeight=height;
  #endif

  // Refresh motor targets using the filtered position and width.
  if(x<HL_X_LEFT)
    rampMotors(-HL_TURN_SPEED,HL_TURN_SPEED,false);
  else if(x>HL_X_RIGHT)
    rampMotors(HL_TURN_SPEED,-HL_TURN_SPEED,false);
  else if(width<OBJECT_WIDTH)
    move_forward(HL_SPEED);
  else if(width>OBJECT_WIDTH+OBJECT_WIDTH_TOLERANCE)
    rampMotors(-HL_BACK_SPEED,-HL_BACK_SPEED,false);
  else
    emergencyStop();
  drawHuskyDashboard(hlObjectName(HL_FOLLOW_ID),x,y,width,height,true);
  } // \loop
