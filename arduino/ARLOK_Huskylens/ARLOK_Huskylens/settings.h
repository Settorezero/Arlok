#ifndef ARLOK_HUSKYLENS_SETTINGS_H
#define ARLOK_HUSKYLENS_SETTINGS_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ServoTimer2.h>
#include <EEPROM.h>

const char FW_VERSION[] PROGMEM="HL 1.0.0";
#define ENABLE_STARTUP_SCREEN
#define LOGO_TIME_MS 500
#define ENABLE_CONFIG_MENU
#define CONFIG_BALANCE_SPEED 150
#define ENABLE_PROPORTIONAL_BALANCE_CORRECTION
#define CONFIG_BALANCE_GAIN 80
#define CONFIG_SAVE_FLASH_MS 300

// Hardware pins
#define MotorRPin 9
#define MotorLPin 10
#define P1 2
#define P2 5
#define trigPin 4
#define echoPin 3
#define buzzer 8
#define DISPLAY_W 128
#define DISPLAY_H 32

// Motor and calibration settings
#define MOTOR_RAMP_STEP 5
#define MOTOR_RAMP_MS 10UL
#define MOTOR_NEUTRAL_MS 100UL
#define MANEUVER_SPEED 250
#define SERVO_CENTER_MIN 1450
#define SERVO_CENTER_MAX 1550
#define BALANCE_LIMIT 150
#define BALANCE_STEP 5
#define BALANCE_TICK_STEP 50

const uint8_t servoL_eeprom=0;
const uint8_t servoR_eeprom=2;
const uint8_t servo_balance_eeprom=4;

// HuskyLens face tracking
#define HL_SPEED 50
#define HL_TURN_SPEED 20
#define HL_BACK_SPEED 20
#define HL_X_LEFT 110
#define HL_X_RIGHT 210
#define OBJECT_WIDTH 90
#define OBJECT_WIDTH_TOLERANCE 20
#define HL_DISPLAY_MS 250UL
#define HL_RETRY_MS 500UL
#define ENABLE_HL_CUSTOM_NAMES

// Learned object IDs must be consecutive, starting at 1.
// This is the expected configuration, not a command to teach the camera.
#define HL_LEARNED_COUNT 2 // huskylens learned THIS number of faces
#define HL_FOLLOW_ID 1 // Arlok will follow THIS ID, ignoring other IDs even if it recognizes them

// Custom names by ID (enable more names when increasing HL_LEARNED_COUNT)
// code is actually made to manage up to 5 custom names
#define HL_ID1_NAME "HAROLD"
#define HL_ID2_NAME "MR.BEAN"
//#define HL_ID3_NAME "PERSON 3"
//#define HL_ID4_NAME "PERSON 4"
//#define HL_ID5_NAME "PERSON 5"

#if HL_LEARNED_COUNT<1 || HL_LEARNED_COUNT>5
  #error "HL_LEARNED_COUNT must be between 1 and 5"
#endif
#if HL_FOLLOW_ID<1 || HL_FOLLOW_ID>HL_LEARNED_COUNT
  #error "HL_FOLLOW_ID must be a configured learned ID"
#endif
#if !defined(HL_ID1_NAME) || (HL_LEARNED_COUNT>=2 && !defined(HL_ID2_NAME)) || (HL_LEARNED_COUNT>=3 && !defined(HL_ID3_NAME)) || (HL_LEARNED_COUNT>=4 && !defined(HL_ID4_NAME)) || (HL_LEARNED_COUNT>=5 && !defined(HL_ID5_NAME))
  #error "Define a name for every configured learned ID"
#endif
#define HL_BAUDRATE 115200

// Face recognition temporal filtering
#define ENABLE_HL_TEMPORAL_FILTER
#define HL_LOST_TIMEOUT_MS 500UL
#define HL_RECOGNITION_COUNT 2

// Progressive slowdown during temporary target loss
#define ENABLE_HL_LOST_SLOWDOWN

// Object position and dimensions filtering (0 = no smoothing)
#define ENABLE_HL_POSITION_FILTER
#define HL_FILTER_WEIGHT 3

#ifdef ENABLE_HL_TEMPORAL_FILTER
  #if HL_LOST_TIMEOUT_MS<1 || HL_RECOGNITION_COUNT<1 || HL_RECOGNITION_COUNT>255
    #error "Invalid HuskyLens temporal filter settings"
  #endif
#endif
#if HL_FILTER_WEIGHT<0 || HL_FILTER_WEIGHT>255
  #error "HL_FILTER_WEIGHT must be between 0 and 255"
#endif

#ifdef ARLOK_DEFINE_GLOBALS
ServoTimer2 MotorL,MotorR;
Adafruit_SSD1306 display(DISPLAY_W,DISPLAY_H,&Wire,-1);
uint16_t servoL_center=1500;
uint16_t servoR_center=1500;
int16_t servo_balance=0;
unsigned long motorLastStep=0;
unsigned long motorNeutralSince=0;
bool motorReversing=false;
bool motorNeutralHold=false;
int actualL=0;
int actualR=0;
#else
extern ServoTimer2 MotorL,MotorR;
extern Adafruit_SSD1306 display;
extern uint16_t servoL_center,servoR_center;
extern int16_t servo_balance;
extern unsigned long motorLastStep,motorNeutralSince;
extern bool motorReversing,motorNeutralHold;
extern int actualL,actualR;
#endif

uint16_t readWordBE(uint8_t addr);
void saveWordBE(uint8_t addr,uint16_t value);
void loadCalibration();
void writeMotors(int l,int r);
int rampValue(int current,int target);
void rampMotors(int l,int r,bool balanced=true);
void emergencyStop();
void move_stop(unsigned long ms=0);
void move_forward(int speed);
void move_forward(int speedL,int speedR);
void timedMove(int l,int r,unsigned long ms);
void move_backward(unsigned long ms);
void move_right(unsigned long ms);
void move_left(unsigned long ms);
bool pressed(uint8_t pin);
void waitRelease(uint8_t pin);
void configMenu();
void sound(uint8_t duration=30,uint16_t pulse=2000);
void drawStartupScreen();
void drawMessage(const __FlashStringHelper *first,const __FlashStringHelper *second,bool reverse=false);
void logoDissolve(const uint8_t *bitmap,uint8_t width,uint8_t height,bool fadeIn);
uint16_t gcd(uint16_t a,uint16_t b);
void drawServoCenterPage(uint8_t page,uint16_t pos,bool reverse=false);
void drawServoBalancePage(int16_t bal,bool reverse=false);
void drawConfigFooter(uint8_t page);
void drawConfigExitPage();
void drawHuskyDashboard(const __FlashStringHelper *status,int x,int y,int width,int height,bool valid,bool force=false);
#endif
