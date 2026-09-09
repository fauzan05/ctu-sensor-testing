#define A_PHASE 2
#define B_PHASE 3

volatile unsigned long aChanges = 0;
volatile unsigned long bChanges = 0;

void setup() {
  Serial.begin(115200);

  pinMode(A_PHASE, INPUT_PULLUP);
  pinMode(B_PHASE, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(A_PHASE),
    isrA,
    CHANGE
  );

  attachInterrupt(
    digitalPinToInterrupt(B_PHASE),
    isrB,
    CHANGE
  );
}

void loop() {
  static unsigned long previousA = 0;
  static unsigned long previousB = 0;

  noInterrupts();

  unsigned long A = aChanges;
  unsigned long B = bChanges;

  interrupts();

  Serial.print("A state=");
  Serial.print(digitalRead(A_PHASE));

  Serial.print("  A pulse=");
  Serial.print(A);
  Serial.print(" (+");
  Serial.print(A - previousA);
  Serial.print(")");

  Serial.print("   |   ");

  Serial.print("B state=");
  Serial.print(digitalRead(B_PHASE));

  Serial.print("  B pulse=");
  Serial.print(B);
  Serial.print(" (+");
  Serial.print(B - previousB);
  Serial.println(")");

  previousA = A;
  previousB = B;

  delay(500);
}

void isrA() {
  aChanges++;
}

void isrB() {
  bChanges++;
}