#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

// ================= OLED SETUP =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= MOTOR PINS =================
int IN1 = 5;   // Motor A forward
int IN3 = 6;   // Motor B forward

// ================= SERVO PINS =================
int servoPollinatePin = 9;   // Servo 1 (pollination)
int servoSearchPin    = 10;  // Servo 2 (searching)

Servo servoPollinate;
Servo servoSearch;

// ================= SIGNAL PIN =================
int flowerPin = 7;   // From ESP32-CAM

// ================= SETUP ======================
void setup() {
  // Motor setup
  pinMode(IN1, OUTPUT);
  pinMode(IN3, OUTPUT);

  // Servo setup
  servoPollinate.attach(servoPollinatePin);
  servoSearch.attach(servoSearchPin);

  servoPollinate.write(0);
  servoSearch.write(90); // Start search servo at center

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for (;;); // Don't proceed, loop forever if OLED not found
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("Ready...");
  display.display();
  delay(1000);

  // Signal pin
  pinMode(flowerPin, INPUT);
}

// ================= LOOP =======================
void loop() {
  // Default: motors move forward slowly
  moveForwardSlow();

  // Search servo always moving slightly
  searchMovement();

  // If ESP32-CAM detects flower
  if (digitalRead(flowerPin) == HIGH) {
    delay(1000); // wait 1s
    stopMotors();

    // === Display Pollination ===
    showText("Pollinating");

    // Smooth pollination action
    delay(1000); // pause before starting
    smoothMoveServo(servoPollinate, 0, 100, 10);   // Slower + smoother
    delay(1000); // hold
    smoothMoveServo(servoPollinate, 100, 0, 10);   // Back slowly
    delay(1000); // pause after finishing

    // Clear message after action
    showText("Searching");
  }
}

// ================= FUNCTIONS =================

// Move motors forward slowly
void moveForwardSlow() {
  analogWrite(IN1, 150);  // Speed 0–255
  analogWrite(IN3, 150);
}

// Stop motors
void stopMotors() {
  analogWrite(IN1, 0);
  analogWrite(IN3, 0);
}

// Smooth servo motion
void smoothMoveServo(Servo &s, int startAngle, int endAngle, int stepDelay) {
  if (startAngle < endAngle) {
    for (int pos = startAngle; pos <= endAngle; pos++) {
      s.write(pos);
      delay(stepDelay);
    }
  } else {
    for (int pos = startAngle; pos >= endAngle; pos--) {
      s.write(pos);
      delay(stepDelay);
    }
  }
}

// Searching servo mimics scanning
void searchMovement() {
  static int pos = 50;   // Start lower
  static int dir = 1;

  pos += dir;
  if (pos > 130) {       // Wider sweep
    dir = -1;
    delay(1000);         // Pause at edge
  }
  if (pos < 50) {
    dir = 1;
    delay(1000);         // Pause at edge
  }

  servoSearch.write(pos);

  // Display "Searching" while scanning
  showText("Searching");
  delay(30);
}

// Show text on OLED
void showText(const char* msg) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println(msg);
  display.display();
}
