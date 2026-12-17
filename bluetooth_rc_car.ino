#include <AFMotor.h> // Install "Adafruit Motor Shield" driver
#include <SoftwareSerial.h> // It comes bundled with the Arduino IDE by default.

// Define motor objects using AFMotor library
AF_DCMotor motor1(1, MOTOR12_1KHZ);  // Motor 1
AF_DCMotor motor2(2, MOTOR12_1KHZ);  // Motor 2
AF_DCMotor motor3(3, MOTOR34_1KHZ);  // Motor 3
AF_DCMotor motor4(4, MOTOR34_1KHZ);  // Motor 4

// Set up SoftwareSerial for Bluetooth communication
SoftwareSerial BTSerial(10, 11);  // RX, TX (you can change pins as needed)

void setup() {
  // Start Bluetooth serial communication
  BTSerial.begin(9600); // Bluetooth module baud rate
  Serial.begin(9600);   // Debugging serial monitor

  // Initialize motors to stop
  motor1.setSpeed(255);
  motor2.setSpeed(255);
  motor3.setSpeed(255);
  motor4.setSpeed(255);
  
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void loop() {
  // Check if data is available from Bluetooth module
  if (BTSerial.available()) {
    char command = BTSerial.read();  // Read incoming Bluetooth data

    // Display the received command on the serial monitor (for debugging)
    Serial.println(command);

    // Check for specific commands to control motors
    switch (command) {
      case 'F':  // Forward command
        moveForward();
        break;
      case 'B':  // Backward command
        moveBackward();
        break;
      case 'L':  // Left command
        turnLeft();
        break;
      case 'R':  // Right command
        turnRight();
        break;
      case 'S':  // Stop all motors
        stopMotors();
        break;
      default:
        stopMotors();  // Default stop if invalid command
        break;
    }
  }
}

// Function to move all motors forward
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

// Function to move all motors backward
void moveBackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

// Turn left: motors 1 and 2 drive forward, motors 3 and 4 coast (released)
void turnLeft() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

// Turn right: motors 3 and 4 drive forward, motors 1 and 2 coast (released)
void turnRight() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

// Function to stop all motors
void stopMotors() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
