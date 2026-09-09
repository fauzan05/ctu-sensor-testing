#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define A_PHASE 2
#define B_PHASE 3

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);


// =====================================
// ENCODER CONFIGURATION
// =====================================

// Encoder 400 PPR
const int PULSES_PER_REV = 400;

// Hasil kalibrasi CT Depth:
// 200 pulse = 1 feet
const float PULSES_PER_FOOT = 200.0;


// =====================================
// ENCODER VARIABLES
// =====================================

volatile long encoderCount = 0;

// true  = PUSH
// false = PULL
volatile bool isPush = true;


// =====================================
// RPM VARIABLES
// =====================================

long previousCount = 0;

unsigned long previousRPMTime = 0;

float rpm = 0;


// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);


  // Encoder input
  // Menggunakan external pull-up resistor 10K
  pinMode(A_PHASE, INPUT);
  pinMode(B_PHASE, INPUT);


  // Interrupt Encoder A
  attachInterrupt(
    digitalPinToInterrupt(A_PHASE),
    encoderISR,
    RISING
  );


  // =====================================
  // OLED
  // =====================================

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
      )) {

    Serial.println("OLED tidak ditemukan!");

    while (true);
  }


  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("CT DEPTH MONITOR");

  display.setCursor(0, 20);
  display.println("Encoder Ready...");

  display.display();


  delay(1000);


  previousRPMTime = millis();
}


// =====================================
// MAIN LOOP
// =====================================

void loop() {


  // =====================================
  // COPY ENCODER DATA
  // =====================================

  noInterrupts();

  long count = encoderCount;
  bool pushStatus = isPush;

  interrupts();


  // =====================================
  // CALCULATE DEPTH
  // =====================================

  // 200 pulse = 1 feet

  float depthFeet =
    (float)count / PULSES_PER_FOOT;



  // =====================================
  // CALCULATE RPM
  // =====================================

  unsigned long now = millis();


  if (now - previousRPMTime >= 500) {


    // Selisih pulse selama 500 ms
    long deltaPulse =
      count - previousCount;


    // Selisih waktu
    unsigned long elapsed =
      now - previousRPMTime;


    // RPM
    rpm =
      ((float)abs(deltaPulse) * 60000.0)
      /
      ((float)PULSES_PER_REV * elapsed);


    previousCount = count;

    previousRPMTime = now;
  }



  // =====================================
  // SERIAL MONITOR
  // =====================================

  Serial.print("Pulse: ");

  Serial.print(count);


  Serial.print(" | RPM: ");

  Serial.print(rpm, 1);


  Serial.print(" | Depth: ");

  Serial.print(depthFeet, 2);

  Serial.print(" ft");


  Serial.print(" | Mode: ");


  if (pushStatus) {

    Serial.println("PUSH");

  } else {

    Serial.println("PULL");
  }



  // =====================================
  // OLED
  // =====================================

  display.clearDisplay();


  // Header
  display.setTextSize(1);

  display.setCursor(0, 0);

  display.println("CT DEPTH MONITOR");


  display.drawLine(
    0,
    10,
    127,
    10,
    SSD1306_WHITE
  );


  // =====================================
  // PULSE
  // =====================================

  display.setCursor(0, 15);

  display.print("Pulse : ");

  display.println(count);



  // =====================================
  // RPM
  // =====================================

  display.setCursor(0, 27);

  display.print("RPM   : ");

  display.println(rpm, 1);



  // =====================================
  // DEPTH
  // =====================================

  display.setCursor(0, 39);

  display.print("Depth : ");

  display.print(depthFeet, 2);

  display.println(" ft");



  // =====================================
  // PUSH / PULL
  // =====================================

  display.setCursor(0, 51);

  display.print("Mode  : ");


  if (pushStatus) {

    display.print("PUSH >>");

  } else {

    display.print("PULL <<");
  }


  display.display();


  delay(50);
}


// =====================================
// ENCODER INTERRUPT
// =====================================

void encoderISR() {


  bool B =
    digitalRead(B_PHASE);


  if (B == LOW) {

    // ===============================
    // PUSH
    // Tubing masuk
    // Depth bertambah
    // ===============================

    encoderCount++;

    isPush = true;

  } else {

    // ===============================
    // PULL
    // Tubing keluar
    // Depth berkurang
    // ===============================

    encoderCount--;

    isPush = false;
  }
}