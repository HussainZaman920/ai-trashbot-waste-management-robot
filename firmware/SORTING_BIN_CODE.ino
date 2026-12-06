#include <Servo.h>
Servo servoMotor;
const int servoPin = 3;

void setup() {
  servoMotor.attach(servoPin);
  servoMotor.write(0); // Matches your manual 0-degree setting
  delay(1000);
}

void loop() {
  // Move from 0 to 180 degrees
  for (int pos = 0; pos <= 180; pos++) { 
    servoMotor.write(pos);
    delay(15); // Adjusts the speed of the movement
  }
  
  delay(1000); // Wait at 180
  
  // Snap back to 0 to restart the loop
  servoMotor.write(0); 
  delay(1000);
}