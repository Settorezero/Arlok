# Arlok Source Code for Arduino IDE

This folder contains Arduino sketches to be used with [Arduino IDE](https://www.arduino.cc/en/main/software) after installing libraries showed in the next paragraph.

Some sketches has a motor setup procedure. I'm working to include this in all sketches. Stay tuned.

## Libraries

You'll need the following libraries installable directly from Arduino IDE otherwise specified (some libraries requires a manual install since are not listed in Arduino IDE).

Following libraries are valid for all the examples:

- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)
- [TimerOne](https://github.com/PaulStoffregen/TimerOne) 
- [Servo Timer 2](https://github.com/nabontra/ServoTimer2) - (manual install)

##### Example-specific libraries

- [VL53L0XV2 by Pololu](https://github.com/pololu/vl53l0x-arduino) (only for Explorere TOF)
- [Huskylens](https://github.com/HuskyLens/HUSKYLENSArduino/tree/master) - (manual install - only for Huskylens example)

## Arduino IDE Setup

Even if you're using the [MakerUNO](https://makeruno.com.my/) or other Arduino UNO compatible boards, simply select _Arduino UNO_ from the board manager. Then select the correct COM port.

## Code examples

- [Explorer](./01_Explorer) : Arlok moves around avoiding obstacles detected with ultrasonic sensor
- [Explorer TOF](./02_Explorer_TOF) : Arlok moves around avoiding obstacles detected with a VL53L0XV2 TOF Sensor (requires the V2 chassis)
- [Line Follower](./03_Linefollower) : Arlok moves following a line painted on the ground
- [Bluetooth Remote](./04_Bluetooth_Remote) : You move Arlok using Bluetooth Classic with an Android phone. Source code for Android app provided too
- [Huskyklens](./05_Huskylens) : Arlok will follow a face using an Huskylens from DFRobot.
