#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------- PINS --------
#define CAP_SENSOR 2
#define IND_SENSOR 3
#define GREEN_LED 7
#define RED_LED 6
#define BLUE_LED 5
#define BUZZER 10
#define TRIG_PIN 9
#define ECHO_PIN 8

#define LEVEL_LIMIT 5

long duration;
float distance;

int degradableCount = 0;
int nonDegradableCount = 0;

bool metalDetected = false;
bool plasticDetected = false;

void setup() {

  Serial.begin(9600);

  pinMode(CAP_SENSOR, INPUT_PULLUP);
  pinMode(IND_SENSOR, INPUT_PULLUP);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("ECO SMART WASTE");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");
  delay(2000);
  lcd.clear();
}

void loop() {

  // -------- ULTRASONIC --------
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration > 0)
    distance = duration * 0.034 / 2;
  else
    distance = 0;

  int capValue = digitalRead(CAP_SENSOR);
  int indValue = digitalRead(IND_SENSOR);

  // Turn OFF indicators first
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // -------- METAL COUNT --------
  if (indValue == LOW && !metalDetected) {
    nonDegradableCount++;
    metalDetected = true;
    Serial.println("Metal Detected");
  }

  if (indValue == HIGH)
    metalDetected = false;

  // -------- PLASTIC COUNT --------
  if (capValue == LOW && !plasticDetected) {
    degradableCount++;
    plasticDetected = true;
    Serial.println("Plastic Detected");
  }

  if (capValue == HIGH)
    plasticDetected = false;

  // -------- LED + BUZZER INDICATION --------

  // 🔴 METAL → Red LED + Buzzer ON
  if (indValue == LOW) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  // 🟢 PLASTIC → Green LED
  if (capValue == LOW) {
    digitalWrite(GREEN_LED, HIGH);
  }

  // 🔵 BIN FULL → Blue LED + Buzzer ON
  if (distance > 0 && distance <= LEVEL_LIMIT) {
    digitalWrite(BLUE_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  // -------- LCD DISPLAY --------
  lcd.setCursor(0, 0);
  lcd.print("D:");
  lcd.print(degradableCount);
  lcd.print(" ND:");
  lcd.print(nonDegradableCount);
  lcd.print("   ");

  lcd.setCursor(0, 1);

  if (distance > 0 && distance <= LEVEL_LIMIT) {
    lcd.print("BIN FULL=");
    lcd.print(distance);
    lcd.print("cm   ");
  } else {
    lcd.print("LEVEL:");
    lcd.print(distance);
    lcd.print("cm   ");
  }

  // -------- SERIAL --------
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | D=");
  Serial.print(degradableCount);
  Serial.print(" | ND=");
  Serial.print(nonDegradableCount);

  if (distance > 0 && distance <= LEVEL_LIMIT)
    Serial.print(" 🔊🔊BIN FULL😷😷");

  Serial.println();

  delay(1000);
}