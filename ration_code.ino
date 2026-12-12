#include <WiFi.h>
#include <HTTPClient.h>
#include<LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include "HX711.h"

// Pin definitions
const int LOADCELL_DOUT_PIN = 2;
const int LOADCELL_SCK_PIN = 4;

HX711 scale;

// Calibration factor from your setup
float calibration_factor = -2992.0;

Servo myServo1;
Servo myServo2;
Servo myServo3;

#define SERVO_PIN1 25
#define SERVO_PIN2 26
#define SERVO_PIN3 27

LiquidCrystal_I2C lcd(0x27, 16,2);
String name1;

#include <Adafruit_Fingerprint.h>
#include <HardwareSerial.h>

HardwareSerial mySerial(2);  // Using Serial2 (GPIO16 - RX2, GPIO17 - TX2)
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

uint8_t id;  // Fingerprint ID to store
int sw = 18;
int i = 0;
int id1;
const char* ssid = "SUSHANT 09";
const char* pwd= "87654321";
WiFiServer server(80);


void setup() {
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    myServo1.setPeriodHertz(50);
    myServo2.setPeriodHertz(50);
    myServo3.setPeriodHertz(50);

    myServo1.attach(SERVO_PIN1,1000, 2400);
    myServo2.attach(SERVO_PIN2,1000, 2400);
    myServo3.attach(SERVO_PIN3,2000, 2400);
    myServo1.write(0);
    myServo2.write(0);
    myServo3.write(0);

  Serial.println("Initializing HX711...");

  // Initialize load cell pins
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);

  // Apply calibration factor and zero the scale
  scale.set_scale(calibration_factor);
  scale.tare();

  Serial.println("HX711 Ready!");

    lcd.backlight();
    lcd.init();
    lcd.setCursor(0, 0);
    lcd.print("IoT Based Fingerprint");
    lcd.setCursor(0, 1);
    lcd.print("System....");
    delay(4000);
    lcd.clear();
    Serial.begin(115200);
    mySerial.begin(57600, SERIAL_8N1, 16, 17); // Baud rate, parity, TX, RX    
    Serial.println("Initializing fingerprint sensor...");
    finger.begin(57600);
    if (finger.verifyPassword()) {
      Serial.println("Fingerprint sensor detected!");
      lcd.print("found Fingerprint");
      delay(2000);
      lcd.clear();
    } else {
      Serial.println("No fingerprint sensor found.");
      lcd.print("No sensor found..");
      delay(2000);
      lcd.clear();
      while (1);
    }
    WiFi.begin(ssid,pwd);
    server.begin();
   pinMode(sw, INPUT);
  while(i<4)
  {
      lcd.setCursor(0,0);
      lcd.print("to enroll hold");
      lcd.setCursor(0,1);
      lcd.print("button ");
      lcd.print(i);
      delay(1500);
      lcd.clear(); 
      int state = digitalRead(sw);
      Serial.println(state);
      if(state == 1) 
      {
        addFinger();
      } 
       i++;

    }
 updateDeviceStatus();
}

void loop() {
  Serial.println("Place your finger on the sensor...");
 id1 = getFingerprintID();

  if (id1 != -1) 
  {
    Serial.print("Fingerprint Matched! ID: ");
    Serial.println(id1);
    lcd.print("found ID :");
    lcd.print(id1);
    delay(2000);
    lcd.clear();
    CheckUserData(id1);
    //get_StudentInfo();
    //insertStudAttendance();
  }
  else 
  {
    //Serial.println("No match found.");
  }
  
  delay(500);  // Wait before the next scan
}

void enrollFingerprint(uint8_t id) {
  int p;
  Serial.println("Place your finger on the sensor...");
  lcd.print("place finger....");
  // Step 1: Capture first image
  while ((p = finger.getImage()) != FINGERPRINT_OK) {
    if (p == FINGERPRINT_NOFINGER) Serial.println("Waiting for finger...");
    delay(500);
  }
  
  Serial.println("Image captured successfully.");
  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) {
    Serial.println("Failed to convert image.");
    return;
  }
  lcd.clear();
  lcd.print("Remove finger..");
  Serial.println("Remove finger.");
  delay(2000);

  // Step 2: Capture second image
  lcd.setCursor(0, 0);
  lcd.print("place same");
  lcd.setCursor(0, 1);
  lcd.print("finger again... ");
  Serial.println("Place the same finger again...");
  while ((p = finger.getImage()) != FINGERPRINT_OK) {
      lcd.print("Faild to enroll...");
      delay(2000);
      lcd.clear();
      lcd.print("Try Again...");
      delay(2000);
      lcd.clear();  

    if (p == FINGERPRINT_NOFINGER) Serial.println("Waiting for finger...");
    delay(500);
  }
  Serial.println("Second image captured successfully.");
  p = finger.image2Tz(2);

  if (p != FINGERPRINT_OK) {
      lcd.print("Faild to enroll...");
      delay(2000);
      lcd.clear();  
      lcd.print("Try Again...");
      delay(2000);
      lcd.clear(); 

      Serial.println("Failed to convert second image.");
      return;
  }

  // Step 3: Create fingerprint model
  p = finger.createModel();

  if (p != FINGERPRINT_OK) {
      lcd.print("Faild to enroll...");
      delay(2000);
      lcd.clear(); 
      lcd.print("Try Again...");
      delay(2000);
      lcd.clear();  
      Serial.println("Failed to create fingerprint model.");
      return;
  }
  else
  {
      lcd.clear();
      lcd.print("Enroll Success...");
      delay(1000);  
      lcd.clear();
    }


  // Step 4: Store fingerprint in memory
  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("Fingerprint stored successfully!");
  } 
  else 
  {
       Serial.println("Failed to store fingerprint.");
      lcd.print("Faild to enroll...");
      delay(2000);
      lcd.clear(); 
      lcd.print("Try Again...");
      delay(2000);
      lcd.clear(); 

    
  }
}
// Function to check fingerprint ID
int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) {
    Serial.println("No finger detected.");
    lcd.print("no finger");
    delay(1000);
    lcd.clear();
    return -1;
  }

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) {
    Serial.println("Failed to process fingerprint.");
    lcd.print("Try Again..");
    return -1;
  }

  p = finger.fingerFastSearch();
  if (p == FINGERPRINT_OK) {
    return finger.fingerID; // Return the matched fingerprint ID
  }

  return -1; // No match found
}
void addFinger()
{
  Serial.println("Enter fingerprint ID (0-127): ");
  lcd.print("Enroll Finger.. ID?");
  delay(2000);
  while(1)
  {
          
      if(Serial.available() > 0)
      {
      String x = Serial.readString();
      int id = x.toInt();

      if(id > 0 && id <= 127)
      {
        lcd.print("found id ");
        lcd.print(id);
        enrollFingerprint(id);
        break;
      }
      else if(id == 0)
      {
        lcd.setCursor(0, 0);
        lcd.print("Waiting for ID");
        delay(1000);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("ID should ");
        lcd.setCursor(0, 1);
        lcd.print("NonZero Value..");
        delay(2000);
        lcd.clear();
       }
      else{
        lcd.setCursor(0, 0);
        lcd.print("found id ");
        lcd.print(id);
        lcd.setCursor(0, 1);
        lcd.print("invalid id ");
        delay(2000);
        lcd.clear();
        lcd.print("ReEnter ID");
        delay(2000);
        lcd.clear();
        }

  }
  
 // enrollFingerprint(id);
 // upadateStudID(); 
}
  Serial.print("Enrolling fingerprint ID #");
  Serial.println(id);

}
void CheckUserData(int id )
{
  WiFiClient client = server.available();
  HTTPClient http;
  String url = "https://aeprojecthub.in/ration/SelectID.php?id="+ String(id);
  http.begin(url);
  int httpCode = http.GET();
  String payload = http.getString();
  Serial.print("Received data is: "); 
  Serial.println(payload);
  lcd.setCursor(0,0);
  lcd.print(payload);
  lcd.clear();
  http.end();
  delay(1000);
  String name         = getValue(payload, "Name");
  String familyMember = getValue(payload, "FamilyMember");
  String mobile       = getValue(payload, "Mobile");
  
  Serial.println(name);
  Serial.println(familyMember);
  Serial.println(mobile);
  lcd.setCursor(0,0);
  lcd.print(name);
  lcd.print("  ");
  lcd.print(familyMember);
  lcd.setCursor(0,1);
  lcd.print(mobile);
  delay(3000);
  lcd.clear();
  int fm = familyMember.toInt();
  while(1)
  {
      int flag = getDeviceStatus();
      if(flag == 1)
      {
          lcd.clear();
          lcd.print(" 1st motor ");
          lcd.print(fm * 2000);
          myServo1.write(90);
          delay(fm * 2000);
          myServo1.write(0);
          delay(2000);
          lcd.clear();
          CheckWeight();


          lcd.print(" 2nd motor ");
          lcd.print(fm * 2000);
          myServo2.write(90);
          delay(fm * 2000);
          myServo2.write(0);
          delay(2000);
          lcd.clear();
          CheckWeight();

          lcd.print(" 3rd motor ");
          lcd.print(fm * 2000);
          myServo3.write(180);
          delay(fm * 2000);
          myServo3.write(0);
          delay(2000);
          lcd.clear();
          CheckWeight();

          uploadData(mobile);
          flag = 0;
          updateDeviceStatus();
          break;
      }
      else
      {
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("waiting for");
          lcd.setCursor(0,1);
          lcd.print("Approvel....");
          delay(1000);
      }
  }

}
String getValue(String data, String key) {
  String target = "\"" + key + "\":\"";
  int startIndex = data.indexOf(target);
  if (startIndex == -1) return "";
  startIndex += target.length();
  int endIndex = data.indexOf("\"", startIndex);
  if (endIndex == -1) return "";
  return data.substring(startIndex, endIndex);
}
int getDeviceStatus()
{
  WiFiClient client = server.available();
  HTTPClient http;
  String url = "https://aeprojecthub.in/getdata.php?id=2&C=F1";
  http.begin(url);
  int httpCode = http.GET();
  String payload = http.getString();
  Serial.print("Received data is: "); 
  Serial.println(payload);
  int status = payload.toInt();
  return status;
}
void updateDeviceStatus()
{
  WiFiClient client = server.available();
  HTTPClient http;
  String url = "https://aeprojecthub.in/updateFlag1.php?id=2&val=0";
  http.begin(url);
  int httpCode = http.GET();
  String payload = http.getString();
  Serial.print("Received data is: "); 
  Serial.println(payload);
}
void uploadData(String  mobile)
{
  WiFiClient client = server.available();
  HTTPClient http;
  String url = "https://aeprojecthub.in/ration/rationData.php?mobile="+ String(mobile);
  http.begin(url);
  int httpCode = http.GET();
  String payload = http.getString();
  Serial.print("Received data is: "); 
  Serial.println(payload);
  lcd.setCursor(0,0);
  lcd.print(payload);
  lcd.clear();
  http.end();
  delay(1000);
}
void CheckWeight() {
  if (scale.is_ready()) {
    // Read average of 5 readings
    float reading = scale.get_units(5);

    Serial.print("Weight: ");
    Serial.print(reading, 1);
    Serial.println(" g");
    if(reading >= 0)
    {
      lcd.setCursor(0,0);
      lcd.print("Weight(gram) ");
      lcd.setCursor(0,1);
      lcd.print(reading);
      delay(3000);
      lcd.clear();
    }
    else
    {
      reading = 0.01;
      lcd.setCursor(0,0);
      lcd.print("Weight(gram) ");
      lcd.setCursor(0,1);
      lcd.print(reading);
      delay(3000);
      lcd.clear();

    }
  }
   else {
    Serial.println("HX711 not found or not ready.");
  }

  delay(500);
}
