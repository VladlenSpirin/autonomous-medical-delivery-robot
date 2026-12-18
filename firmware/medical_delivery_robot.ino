
#include <Arduino.h>
#include <stdint.h>
#include "Wire.h"

int QRE1113_Pinl = 0; //left sensor connected to analog 0
int QRE1113_Pinc = 1; //center sensor connected to analog 1
int QRE1113_Pinr = 2; //right sensor connected to analog 2

// EDSGN: Based on how you set up your motor, you may need to reverse one or both motors.
// To reverse a motor's direction, change its value from false to true.

#define reverseL false
#define reverseR false
/*** EDSGN note
Constants that are used in the code: 
LINETHRESHOLD is the level to detect if the sensor is on the line or not. 
If the sensor value is greater than this the sensor is above a DARK line.

SPEED sets the nominal speed


***/
#define LINETHRESHOLD 400 // This threshold should be updated with the number from your testing 
#define SPEED 65  // sets the nominal speed. Set to any number from 0 - 255.
#define EXTRA 20  // sets the increase in speed when turning needed. Set to any number from 0 - 255.
/*EDSGN: End of code you need to switch for LINETHRESHOLD AND SPEED*/



void setup()
{
  pinMode(8, INPUT_PULLUP); //Use to halt motor movement (ground)

  Serial.begin(9600);
  Serial.println("Starting sketch for real.");


  //*****Set application settings and enable driver*****//



  pinMode(3, OUTPUT); // Motor L velocity set (PWM)
  pinMode(4, OUTPUT); // Motor L pin 1
  pinMode(5, OUTPUT); // Motor L pin 2
  
  pinMode(6, OUTPUT); // Driver enable
  
  pinMode(7, OUTPUT); // Motor R velocity set (PWM)
  pinMode(8, OUTPUT); // Motor R pin 1
  pinMode(9, OUTPUT); // Motor R pin 2

  // Enable the motor driver

  digitalWrite(6, HIGH);

  // Set up serial feedback

  Serial.begin(9600);
  Serial.println("motor set up");
  delay(500);

   // Serial.begin(9600);
    Serial.println("Arduino Lab: Line Follower Bot");
    Serial.println("------------------------------------------");
    delay(2000);
    Serial.println("IR Sensor Readings: ");
    delay(500);
}

void loop()
{
int right = analogRead(QRE1113_Pinr);

int left = analogRead(QRE1113_Pinl);

int center = analogRead(QRE1113_Pinc);


    if((left> LINETHRESHOLD) && (center> LINETHRESHOLD) && (right > LINETHRESHOLD) )
    {
      setVel(0, 0);
            Serial.println("Line everywhere stop");

    }
    // if on the line drive left and right at the same speed (left is CCW / right is CW)
   else if(center > LINETHRESHOLD)
    {
        setVel(SPEED, SPEED);
Serial.println("Line under center, driving forward");
Serial.println(center);
    }

    // if the line is under the right sensor, adjust relative speeds to turn to the right
    else if(right > LINETHRESHOLD)
  //  if(right > LINETHRESHOLD)
    {
       setVel(SPEED+EXTRA, -(SPEED+EXTRA));
Serial.println("Turning right");
Serial.println(right);

    }

    // if the line is under the left sensor, adjust relative speeds to turn to the left
    else if(left > LINETHRESHOLD)
    {
      setVel(-(SPEED+EXTRA), (SPEED+EXTRA));
       // myMotorDriver.setDrive( LEFT_MOTOR, 1, (SPEED+30));
        // myMotorDriver.setDrive( RIGHT_MOTOR, 0, SPEED+30);
Serial.println("Turning left");
Serial.println(left);

    }

    // if all sensors are on black or up in the air, stop the motors.
    // otherwise, run motors given the control speeds above.

    else
    {
       // myMotorDriver.setDrive( LEFT_MOTOR, 0, SPEED);
       // myMotorDriver.setDrive( RIGHT_MOTOR, 0, SPEED);
    setVel(-(SPEED+EXTRA), -(SPEED+EXTRA));
    Serial.println("Line nowhere. Back up?");
    }
    delay(100);  //$$$ add a delay to decrease sensitivity. Number is in miliseconds
}


void setVel(int speedL, int speedR){ // defines setVel function

  if(reverseR){speedR *= -1;}
  if(reverseL){speedL *= -1;}
  
  if(abs(speedL) > 255){speedL = 255;}
  if(abs(speedR) > 255){speedR = 255;}
  
  if(speedL < 0){
    analogWrite(3, -1 * speedL);
    digitalWrite(4, HIGH);
    digitalWrite(5, LOW);
  }else{
    analogWrite(3, speedL);
    digitalWrite(4, LOW);
    digitalWrite(5, HIGH);
  }
  
  if(speedR < 0){
    analogWrite(9, -1 * speedR);
    digitalWrite(7, HIGH);
    digitalWrite(8, LOW);
  }else{
    analogWrite(9, speedR);
    digitalWrite(7, LOW);
    digitalWrite(8, HIGH);
  }
}
