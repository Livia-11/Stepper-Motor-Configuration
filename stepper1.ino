#include <Stepper.h>

// Define the number of steps per revolution of your stepper motor (28BYJ-48 with 64:1 gear ratio)
const int stepsPerRevolution = 2048; // 2048 steps ≈ 360° for 28BYJ-48

// Define the pins connected to the ULN2003 driver inputs
const int in1Pin = 8;
const int in2Pin = 9;
const int in3Pin = 10;
const int in4Pin = 11;

// Create Stepper object
Stepper myStepper(stepsPerRevolution, in1Pin, in3Pin, in2Pin, in4Pin);

void setup() {
// Set motor speed (adjust as needed)
myStepper.setSpeed(10); // RPM

// Initialize Serial Monitor
Serial.begin(9600);
Serial.println("Stepper Motor Ready. Type 'rotate <degrees>' (e.g., rotate 180 or rotate -90).");
}

void loop() {
// Check if there is input in Serial Monitor
if (Serial.available() > 0) {
String input = Serial.readStringUntil('\n'); // read input until newline
input.trim(); // remove spaces and newline characters

if (input.startsWith("rotate")) {
  // Extract the degrees part
  int spaceIndex = input.indexOf(' ');
  if (spaceIndex > 0) {
    String degreeStr = input.substring(spaceIndex + 1);
    int degrees = degreeStr.toInt();

    // Convert degrees to steps
    long steps = (long)degrees * stepsPerRevolution / 360;

    Serial.print("Rotating ");
    Serial.print(degrees);
    Serial.println(" degrees...");

    // Rotate motor
    myStepper.step(steps);

    Serial.println("Done.");
  }
}


}
}
