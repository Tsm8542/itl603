#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Initialize MFRC522
LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD initialization (check if address is 0x27 or 0x3F)

void setup() {
  Serial.begin(9600);  // Start the serial communication with NodeMCU

  SPI.begin();  // Initialize SPI bus
  mfrc522.PCD_Init();  // Initialize MFRC522 RFID reader

  lcd.init();
  lcd.backlight();  // Turn on LCD backlight

  lcd.setCursor(0, 0);
  lcd.print("Scan Item...");
}

String getUID() {
  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    content += String(mfrc522.uid.uidByte[i], HEX);
  }
  content.toUpperCase();
  return content;
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  String uid = getUID();
  Serial.println(uid);  // Send UID to NodeMCU via Serial communication

  String item = "";
  int price = 0;

  // Map the RFID UID to items (replace with your actual UIDs)
  if (uid == "7297745C") {
    item = "Rice 1kg";
    price = 20;
  } else if (uid == "F175D3AD") {
    item = "Milk";
    price = 30;
  } else if (uid == "1FDC1AD") {
    item = "Biscuit";
    price = 10;
  } else if (uid == "918AB7AD") {
    item = "Yoghurt";
    price = 10;
  } else if (uid == "F175D3AD") {
    item = "Mango";
    price = 10;
  } else if (uid == "B1A2C4AD") {
    item = "Wheat 2kg";
    price = 10;
  } else if (uid == "E3DE4F6") {
    item = "Oats";
    price = 25;
  } else {
    item = "Unknown";
    price = 0;
  }

  // Display item info on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(item);
  lcd.setCursor(0, 1);
  lcd.print("Sending to server");
  // lcd.clear();

  delay(2000);  // Wait before sending next UID to NodeMCU

  mfrc522.PICC_HaltA();  // Halt the current RFID scan
}