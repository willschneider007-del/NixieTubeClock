#include <DS3231.h>
#include <Wire.h>

const int ser = 7;
const int srclk = 8;
const int rclk = 9;

const int hourButton = 0;
const int minuteButton = 1;

//bool runonce = true;
bool lastHourState = false;
bool lastMinuteState = false;

DS3231 myRTC;

bool hPM = false;
bool h24 = false;
//int timeFull = myRTC.getHour(h24, hPM)*100+myRTC.getMinute();

byte intToBCD (uint8_t input){
  return ((input/10) << 4) | (input %10);
}

void setup() {
  // initialize digital pin LED_BUILTIN as an output
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(ser, OUTPUT); //SER
  pinMode(srclk, OUTPUT); //SRCLK
  pinMode(rclk, OUTPUT); //RCLK

  pinMode(hourButton, INPUT_PULLUP);
  pinMode(minuteButton, INPUT_PULLUP);

  Serial.begin(9600);
  Wire.begin();               // must come before any RTC calls
  myRTC.setClockMode(false);  // 24-hour mode
  
}

// the loop function runs over and over again forever
void loop() {
  int timeFull = myRTC.getHour(h24, hPM)*100+myRTC.getMinute();
  int minutes = timeFull %100;
  int hours = (timeFull - minutes)/100;
  bool currentHourButton = digitalRead(hourButton);
  bool currentMinutesButton = digitalRead(minuteButton);
  //Serial.println("Current Hour Button Status: " + currentHourButton);
  if(currentHourButton && !lastHourState) { //rising edge detection
    hours = (hours +1) % 24;
    timeFull = hours*100 + minutes;
    myRTC.setHour(hours);
    Serial.println(timeFull);
    
  }

  if(currentMinutesButton && !lastMinuteState) { //rising edge detection
    minutes = (minutes + 1) % 60;
    myRTC.setMinute(minutes);
    timeFull = hours*100 + minutes;
    Serial.println(timeFull);
  }

  //timeFull = hours << 8 + minutes;
  digitalWrite(rclk, LOW);
  shiftOut(ser, srclk, MSBFIRST, intToBCD(hours));
  shiftOut(ser, srclk, MSBFIRST, intToBCD(minutes));
  digitalWrite(rclk, HIGH);
  
  lastHourState = currentHourButton;
  lastMinuteState = currentMinutesButton;
}
