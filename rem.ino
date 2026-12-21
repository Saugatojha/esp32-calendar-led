/*
  ESP32 Google Calendar LED Task Notifier
  FINAL DEBUGGED VERSION
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// ================= WIFI + GOOGLE SCRIPT =================
// Your Wi-Fi name/password and the Apps Script URL live in secrets.h (not committed).
// Copy secrets.example.h to secrets.h and fill in your own values.
#include "secrets.h"
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* url = CALENDAR_SCRIPT_URL;

// ================= TIMING =================
#define CALENDAR_INTERVAL 10000
#define STATUS_INTERVAL   2000

unsigned long lastCalendarCheck = 0;
unsigned long lastStatusPrint = 0;

// ================= TASK SETUP =================
#define NBR_EVENTS 4

String possibleEvents[NBR_EVENTS] = {
  "coding",
  "assignment",
  "studying",
  "anime"
};

byte LEDpins[NBR_EVENTS]    = {2, 21, 27, 26};
byte switchPins[NBR_EVENTS] = {25, 33, 32, 19};

// ================= STATES =================
enum TaskState { NONE, DUE, DONE };
TaskState taskState[NBR_EVENTS];
bool acknowledged[NBR_EVENTS];

// ================= GLOBALS =================
String calendarData = "";
WiFiClientSecure client;
HTTPClient https;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== ESP32 CALENDAR TASK SYSTEM ===");

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  for (int i = 0; i < NBR_EVENTS; i++) {
    pinMode(LEDpins[i], OUTPUT);
    digitalWrite(LEDpins[i], LOW);

    pinMode(switchPins[i], INPUT_PULLUP);

    taskState[i] = NONE;
    acknowledged[i] = false;
  }
}

// ================= LOOP =================
void loop() {
  if (millis() - lastCalendarCheck >= CALENDAR_INTERVAL) {
    getCalendar();
    lastCalendarCheck = millis();
  }

  manageTasks();
  updateLEDs();

  if (millis() - lastStatusPrint >= STATUS_INTERVAL) {
    printStatus();
    lastStatusPrint = millis();
  }
}

// ================= GOOGLE CALENDAR =================
void getCalendar() {
  Serial.println("\n--- Fetching Calendar ---");

  client.setInsecure();

  if (!https.begin(client, url)) {
    Serial.println("HTTPS begin FAILED");
    return;
  }

  https.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);

  int httpCode = https.GET();
  Serial.print("HTTP Code: ");
  Serial.println(httpCode);

  if (httpCode == HTTP_CODE_OK) {
    calendarData = https.getString();
    calendarData.toLowerCase();
    calendarData.trim();

    Serial.print("RAW CALENDAR DATA => ");
    Serial.println(calendarData);
  } else {
    Serial.println("Calendar request FAILED");
    calendarData = "";
  }

  https.end();
}

// ================= TASK MANAGER =================
void manageTasks() {
  for (int i = 0; i < NBR_EVENTS; i++) {

    bool eventExists = taskHere(i);
    bool buttonPressed = (digitalRead(switchPins[i]) == LOW);

    switch (taskState[i]) {

      case NONE:
        if (eventExists && !acknowledged[i]) {
          taskState[i] = DUE;
          Serial.println("TASK DUE -> " + possibleEvents[i]);
        }
        break;

      case DUE:
        if (buttonPressed) {
          delay(200); // debounce
          taskState[i] = DONE;
          acknowledged[i] = true;
          Serial.println("TASK ACKNOWLEDGED -> " + possibleEvents[i]);
        }
        else if (!eventExists) {
          taskState[i] = NONE;
          acknowledged[i] = false;
        }
        break;

      case DONE:
        if (!eventExists) {
          taskState[i] = NONE;
          acknowledged[i] = false;
          Serial.println("TASK CLEARED -> " + possibleEvents[i]);
        }
        break;
    }
  }
}

// ================= LED CONTROL =================
void updateLEDs() {
  for (int i = 0; i < NBR_EVENTS; i++) {
    digitalWrite(LEDpins[i],
      taskState[i] == DUE ? HIGH : LOW);
  }
}

// ================= STATUS PRINT =================
void printStatus() {
  Serial.println("\n----- TASK STATUS -----");
  for (int i = 0; i < NBR_EVENTS; i++) {
    Serial.print(possibleEvents[i]);
    Serial.print(" : ");

    if (taskState[i] == NONE) Serial.println("NONE");
    else if (taskState[i] == DUE) Serial.println("DUE (LED ON)");
    else Serial.println("DONE (ACK)");
  }
}

// ================= SEARCH =================
bool taskHere(int task) {
  if (calendarData.length() == 0) return false;
  return calendarData.indexOf(possibleEvents[task]) != -1;
}
