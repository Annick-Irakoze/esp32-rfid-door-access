# RFID Door Access System

A door lock that opens only for a registered RFID card. I built it with an ESP32, an RFID card reader, a servo motor that moves the door, and a small LCD screen that shows what is happening.

## How it works

- Scan an RFID card on the reader. If it is the saved card, the screen shows "Access Granted", the servo turns to open the door for 3 seconds, then turns back to close it.
- If the card is not the saved one, the screen shows "Access Denied" and the door stays closed.
- To save a card, touch the wire button to ground to enter register mode, then scan the new card. The screen shows "Card Saved".

## How it is wired

- ESP32
- MFRC522 RFID reader: SS on GPIO 5, RST on GPIO 27, SPI on GPIO 18, 19, and 23
- Servo motor on GPIO 25: 0 degrees is closed, 90 degrees is open
- LCD screen (16x2, I2C address 0x27) on the I2C pins, SDA 21 and SCL 22
- Wire button on GPIO 32: touch it to ground to enter register mode

## One thing to know

The saved card is kept in memory while the system is on. It is not saved to permanent storage, so after a restart you need to register the card again.

## Tech used

- ESP32 microcontroller
- C++ with the Arduino framework, written in Arduino IDE
- MFRC522 RFID reader
- Servo motor
- LCD screen over I2C
- Libraries: MFRC522, ESP32Servo, LiquidCrystal_I2C

## How to run it

1. Wire the reader, servo, LCD, and button as listed above
2. Open the sketch in Arduino IDE, select your ESP32 board, and upload
3. Open the Serial Monitor at 115200 baud to see the card IDs and messages
4. Touch the wire button to ground, scan a card to save it, then scan the same card again to open the door

## Files

- The `.ino` sketch: all of the code, including card reading, register mode, the LCD messages, and the servo control
