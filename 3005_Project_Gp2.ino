#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

// Declaration for SSD1306 display connected using I2C
#define OLED_RESET -1  // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Servo L_servo;
Servo R_servo;

// Declare scores variable outside loop to persist its value
int scores = 0;

void setup() {
  // Initialize serial communication at 9600 bits per second
  Serial.begin(9600);
  
  // Initialize servos
  L_servo.attach(9);
  R_servo.attach(10);
  
  // Initialize OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  
  // Clear the buffer and display initial text
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
  
  Serial.println("System initialized");
}

void loop() {
  // Read analog inputs
  int Score = analogRead(A2);
  int Servo_L = analogRead(A1);
  int Servo_R = analogRead(A0);
  
  // Convert the analog reading to voltage (0-5V)
  float voltage = Score * (5.0 / 1023.0);
  
  // Process score logic
  if(voltage >= 1.0) {  // Compare with 1.0 (voltage threshold)
    scores += 1;
  }
  
  // Map servo values from analog range (0-1023) to servo range (0-180)
  int L_servo_angle = map(Servo_L, 0, 1023, 0, 90);
  int R_servo_angle = map(Servo_R, 1023, 0, 0, 90);
  
  // Write to servos using the correct servo objects
  L_servo.write(L_servo_angle);
  R_servo.write(R_servo_angle);
  
  // Print serial data
  Serial.print("Score: ");
  Serial.print(voltage);
  Serial.println("V");
  Serial.print("Scores count: ");
  Serial.println(scores);
  Serial.print("L_Servo_value: ");
  Serial.print(L_servo_angle);
  Serial.print(" | R_Servo_value: ");
  Serial.println(R_servo_angle);
  
  // Update OLED display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("Score System");
  display.print("Voltage: ");
  display.print(voltage);
  display.println("V");
  display.print("Total Score: ");
  display.println(scores);
  display.print("L Servo: ");
  display.println(L_servo_angle);
  display.print("R Servo: ");
  display.println(R_servo_angle);
  display.display();
  
  delay(50);
}