
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "ResQPath"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <SPI.h>
#include <MFRC522.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// RFID pins
#define SS_PIN  5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);

// IR sensor pins
#define IR1 32
#define IR2 33

// Road 1 LEDs
#define R1_RED    25
#define R1_YELLOW 26
#define R1_GREEN  27

// Road 2 LEDs
#define R2_RED    14
#define R2_YELLOW 12
#define R2_GREEN  13

// Replace with your actual authorized card UID
String authorizedUID = "DE AD BE EF";

// Timings
const unsigned long NORMAL_TIME = 5000;
const unsigned long YELLOW_TIME = 2000;
const unsigned long EMERGENCY_WAIT = 5000;
const unsigned long EMERGENCY_MAX = 15000;

unsigned long previousMillis = 0;
unsigned long emergencyStart = 0;

int trafficState = 0;
int emergencyRoad = 0;

bool emergencyPending = false;
bool emergencyActive = false;

enum Road {
  NO_ROAD,
  ROAD_1,
  ROAD_2
};

// Convert RFID UID into readable format
String getCardUID() {
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      uid += " ";
    }
  }

  uid.toUpperCase();
  return uid;
}

// Turn off all traffic LEDs
void allRed() {
  digitalWrite(R1_RED, HIGH);
  digitalWrite(R1_YELLOW, LOW);
  digitalWrite(R1_GREEN, LOW);

  digitalWrite(R2_RED, HIGH);
  digitalWrite(R2_YELLOW, LOW);
  digitalWrite(R2_GREEN, LOW);
}

// Normal traffic: Road 1 green
void road1Green() {
  digitalWrite(R1_RED, LOW);
  digitalWrite(R1_YELLOW, LOW);
  digitalWrite(R1_GREEN, HIGH);

  digitalWrite(R2_RED, HIGH);
  digitalWrite(R2_YELLOW, LOW);
  digitalWrite(R2_GREEN, LOW);
}

// Normal traffic: Road 2 green
void road2Green() {
  digitalWrite(R1_RED, HIGH);
  digitalWrite(R1_YELLOW, LOW);
  digitalWrite(R1_GREEN, LOW);

  digitalWrite(R2_RED, LOW);
  digitalWrite(R2_YELLOW, LOW);
  digitalWrite(R2_GREEN, HIGH);
}

// Emergency clearance for Road 1
void emergencyRoad1() {
  allRed();
  delay(1000);

  digitalWrite(R1_RED, LOW);
  digitalWrite(R1_GREEN, HIGH);

  emergencyActive = true;
  emergencyRoad = ROAD_1;
  emergencyStart = millis();

  Blynk.virtualWrite(V0, "EMERGENCY - ROAD 1");
}

// Emergency clearance for Road 2
void emergencyRoad2() {
  allRed();
  delay(1000);

  digitalWrite(R2_RED, LOW);
  digitalWrite(R2_GREEN, HIGH);

  emergencyActive = true;
  emergencyRoad = ROAD_2;
  emergencyStart = millis();

  Blynk.virtualWrite(V0, "EMERGENCY - ROAD 2");
}

// Check RFID card
void checkRFID() {

  if (!rfid.PICC_IsNewCardPresent()) return;

  if (!rfid.PICC_ReadCardSerial()) return;

  String scannedUID = getCardUID();

  Serial.print("Scanned UID: ");
  Serial.println(scannedUID);

  if (scannedUID == authorizedUID) {

    Serial.println("Authorized Emergency Vehicle!");

    emergencyPending = true;
    emergencyStart = millis();

    Blynk.virtualWrite(V1, "Authorized Ambulance");

  } else {

    Serial.println("Unauthorized Card!");

    Blynk.virtualWrite(V1, "Unauthorized Card");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// Identify which road has the approaching vehicle
int detectRoad() {

  // Assumption: IR sensor output is LOW when vehicle is detected
  bool road1Detected = (digitalRead(IR1) == LOW);
  bool road2Detected = (digitalRead(IR2) == LOW);

  if (road1Detected && !road2Detected) {
    return ROAD_1;
  }

  if (road2Detected && !road1Detected) {
    return ROAD_2;
  }

  return NO_ROAD;
}

// Handle emergency vehicle
void handleEmergency() {

  if (emergencyPending && !emergencyActive) {

    int detectedRoad = detectRoad();

    if (detectedRoad == ROAD_1) {
      Serial.println("Emergency Vehicle on Road 1");
      emergencyPending = false;
      emergencyRoad1();
    }

    else if (detectedRoad == ROAD_2) {
      Serial.println("Emergency Vehicle on Road 2");
      emergencyPending = false;
      emergencyRoad2();
    }

    else if (millis() - emergencyStart >= EMERGENCY_WAIT) {
      Serial.println("No clear road detected. Cancelling request.");
      emergencyPending = false;
      Blynk.virtualWrite(V1, "No vehicle detected");
    }
  }

  // Restore normal traffic after vehicle passes
  if (emergencyActive) {

    int sensorPin = (emergencyRoad == ROAD_1) ? IR1 : IR2;

    bool vehiclePassed = (digitalRead(sensorPin) == HIGH);

    if (vehiclePassed ||
        millis() - emergencyStart >= EMERGENCY_MAX) {

      Serial.println("Emergency Clearance Completed");

      emergencyActive = false;
      emergencyRoad = NO_ROAD;

      allRed();

      Blynk.virtualWrite(V0, "Normal Traffic");
      Blynk.virtualWrite(V1, "Emergency Cleared");

      previousMillis = millis();
    }
  }
}

// Normal traffic signal operation
void normalTraffic() {

  if (emergencyPending || emergencyActive) return;

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= NORMAL_TIME) {

    previousMillis = currentMillis;

    if (trafficState == 0) {

      road1Green();
      trafficState = 1;

      Blynk.virtualWrite(V0, "Road 1 Green");
      Serial.println("Road 1 Green");

    } else {

      road2Green();
      trafficState = 0;

      Blynk.virtualWrite(V0, "Road 2 Green");
      Serial.println("Road 2 Green");
    }
  }
}

void setup() {

  Serial.begin(115200);

  // Configure LED pins
  pinMode(R1_RED, OUTPUT);
  pinMode(R1_YELLOW, OUTPUT);
  pinMode(R1_GREEN, OUTPUT);

  pinMode(R2_RED, OUTPUT);
  pinMode(R2_YELLOW, OUTPUT);
  pinMode(R2_GREEN, OUTPUT);

  // Configure IR sensors
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  // Initialize RFID
  SPI.begin(18, 19, 23, SS_PIN);
  rfid.PCD_Init();

  allRed();

  Serial.println("ResQPath System Starting...");

  // Connect to WiFi and Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("ResQPath Ready!");

  road1Green();
  trafficState = 1;
  previousMillis = millis();

  Blynk.virtualWrite(V0, "Road 1 Green");
}

void loop() {

  Blynk.run();

  checkRFID();

  handleEmergency();

  normalTraffic();
}

