#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// RFID pins
#define SS_PIN 5
#define RST_PIN 27

// Wire button pin
#define BUTTON_PIN 32

// Servo pin
#define SERVO_PIN 25

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Objects
MFRC522 reader(SS_PIN, RST_PIN);
Servo doorServo;

// Saved allowed card
String allowedUID = "";

// Register mode
bool registerMode = false;
bool lastButtonState = HIGH;

String getCardUID() {
  if (!reader.PICC_IsNewCardPresent()) return "";
  if (!reader.PICC_ReadCardSerial()) return "";

  String uid = "";

  Serial.print("RFID Decimal: ");

  for (byte i = 0; i < reader.uid.size; i++) {
    Serial.print(reader.uid.uidByte[i], DEC);
    uid += String(reader.uid.uidByte[i], DEC);

    if (i < reader.uid.size - 1) {
      Serial.print(", ");
      uid += " ";
    }
  }

  Serial.println();

  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();

  return uid;
}

void showReadyScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan RFID Card");

  lcd.setCursor(0, 1);
  if (allowedUID == "") {
    lcd.print("No Card Saved");
  } else {
    lcd.print("System Ready");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("System is starting");

  // Wire button
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // LCD
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("RFID System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);

  // RFID
  SPI.begin(18, 19, 23, SS_PIN);
  reader.PCD_Init();
  reader.PCD_DumpVersionToSerial();

  // Servo
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);   // closed position

  showReadyScreen();
}

void loop() {
  // Fake button using wire:
  // Touch GPIO 32 to GND to enter register mode
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    registerMode = true;

    Serial.println("REGISTER MODE ENABLED");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Register Mode");
    lcd.setCursor(0, 1);
    lcd.print("Scan New Card");

    delay(300);
  }

  lastButtonState = buttonState;

  String uid = getCardUID();

  if (uid == "") {
    return;
  }

  if (registerMode) {
    allowedUID = uid;
    registerMode = false;

    Serial.println("CARD REGISTERED");
    Serial.print("Saved UID: ");
    Serial.println(allowedUID);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Card Saved");
    lcd.setCursor(0, 1);
    lcd.print("Registered");

    delay(2000);
    showReadyScreen();
    return;
  }

  lcd.clear();

  if (uid == allowedUID) {
    Serial.println("ACCESS GRANTED");

    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
    lcd.setCursor(0, 1);
    lcd.print("Door Opening");

    doorServo.write(90);   // open
    delay(3000);

    doorServo.write(0);    // close

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Door Closed");
    delay(1000);
  } 
  else {
    Serial.println("ACCESS DENIED");

    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Try Again");

    delay(2000);
  }

  showReadyScreen();
}