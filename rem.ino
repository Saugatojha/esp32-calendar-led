/* ESP32 Google Calendar Event Fetcher with Auto LED Shutoff
   Modified to automatically turn off LED when switch is pressed
   ESP32 adaptation with auto-shutoff feature
*/

// ================= DEBUG MACROS =================
#define DEBUG
#ifdef DEBUG
  #define DPRINT(...)   Serial.print(__VA_ARGS__)
  #define DPRINTLN(...) Serial.println(__VA_ARGS__)
#else
  #define DPRINT(...)
  #define DPRINTLN(...)
#endif

// ================= ESP32 LIBRARIES =================
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// ================= NETWORK CREDENTIALS =================
const char* ssid = "CG2.4";
const char* password = "9762883635";

// ================= GOOGLE SCRIPT =================
const char* GScriptId = "AKfycbzZ0vizBiytS18-95X-HLDD_CdzU-C1M12fCNySlQzV5No6HPfzsdQzHn1Ei7k7fxVmlw";
String url = String("https://script.google.com/macros/s/AKfycbzZ0vizBiytS18-95X-HLDD_CdzU-C1M12fCNySlQzV5No6HPfzsdQzHn1Ei7k7fxVmlw/exec");

// ================= TIMING =================
#define UPDATETIME 10000  // 10 seconds
unsigned long entryCalendar = 0;
unsigned long entryPrintStatus = 0;

// ================= EVENTS =================
#define NBR_EVENTS 4
String possibleEvents[NBR_EVENTS] = {"cricket", "assignment", "studying", "ID_CARD"};

// ESP32 pin numbers
byte LEDpins[NBR_EVENTS] = {2, 21, 27, 26};
byte switchPins[NBR_EVENTS] = {25, 33, 32, 19};

// ================= TASK STATE =================
enum TaskState {
  none,
  due,
  done
};

TaskState taskState[NBR_EVENTS];

// ================= AUTO SHUTOFF TIMER =================
#define AUTO_SHUTOFF_DELAY 2000  // 2 seconds after pressing button
unsigned long doneTime[NBR_EVENTS];  // Track when task was marked done

// ================= GLOBALS =================
String calendarData = "";
WiFiClientSecure client;
HTTPClient https;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  connectToWiFi();
  
  for (int i = 0; i < NBR_EVENTS; i++) {
    pinMode(LEDpins[i], OUTPUT);
    digitalWrite(LEDpins[i], LOW);
    pinMode(switchPins[i], INPUT_PULLUP);
    taskState[i] = none;
    doneTime[i] = 0;
  }
}

// ================= LOOP =================
void loop() {
  if (millis() - entryCalendar > UPDATETIME) {
    getCalendar();
    entryCalendar = millis();
  }
  
  manageStatus();
  setActivePins();
  
  if (millis() - entryPrintStatus > 2000) {
    printStatus();
    entryPrintStatus = millis();
  }
}

// ================= WIFI =================
void connectToWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ================= GOOGLE CALENDAR FETCH =================
void getCalendar() {
  Serial.println("\nRequesting Google Calendar data...");
  
  client.setInsecure();  // REQUIRED for Google HTTPS
  
  if (!https.begin(client, url)) {
    Serial.println("HTTPS begin failed");
    return;
  }
  
  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  
  int httpCode = https.GET();
  
  if (httpCode == HTTP_CODE_OK) {
    calendarData = https.getString();
    Serial.println("Calendar Data:");
    Serial.println(calendarData);
  } else {
    Serial.print("HTTP Error: ");
    Serial.println(httpCode);
  }
  
  https.end();
}

// ================= STATUS MANAGEMENT (MODIFIED) =================
void manageStatus() {
  for (int i = 0; i < NBR_EVENTS; i++) {
    switch (taskState[i]) {
      case none:
        // Event appears in calendar - turn LED ON
        if (taskHere(i)) {
          taskState[i] = due;
          Serial.print("Task ");
          Serial.print(possibleEvents[i]);
          Serial.println(" is DUE!");
        }
        break;
        
      case due:
        // Two ways to turn OFF:
        // 1. Button pressed (manual completion)
        if (digitalRead(switchPins[i]) == LOW) {
          taskState[i] = done;
          doneTime[i] = millis();
          Serial.print("Task ");
          Serial.print(possibleEvents[i]);
          Serial.println(" marked DONE by button!");
        }
        // 2. Event disappeared from calendar (time ended) - AUTO OFF
        else if (!taskHere(i)) {
          taskState[i] = none;
          digitalWrite(LEDpins[i], LOW);
          Serial.print("Task ");
          Serial.print(possibleEvents[i]);
          Serial.println(" ended in calendar - LED AUTO OFF!");
        }
        break;
        
      case done:
        // Reset after delay OR if event disappears from calendar
        if (!taskHere(i) || (millis() - doneTime[i] > AUTO_SHUTOFF_DELAY)) {
          taskState[i] = none;
          digitalWrite(LEDpins[i], LOW);
          Serial.print("Task ");
          Serial.print(possibleEvents[i]);
          Serial.println(" reset to NONE");
        }
        break;
    }
  }
}

// ================= LED CONTROL (MODIFIED) =================
void setActivePins() {
  for (int i = 0; i < NBR_EVENTS; i++) {
    // LED ON only when due, OFF for done and none
    if (taskState[i] == due) {
      digitalWrite(LEDpins[i], HIGH);
    } else {
      digitalWrite(LEDpins[i], LOW);
    }
  }
}

// ================= STATUS PRINT =================
void printStatus() {
  for (int i = 0; i < NBR_EVENTS; i++) {
    Serial.print("Task ");
    Serial.print(possibleEvents[i]);
    Serial.print(": ");
    
    switch(taskState[i]) {
      case none: Serial.println("NONE"); break;
      case due: Serial.println("DUE (LED ON)"); break;
      case done: Serial.println("DONE (LED OFF)"); break;
    }
  }
  Serial.println("-------------------");
}

// ================= EVENT SEARCH =================
bool taskHere(int task) {
  return (calendarData.indexOf(possibleEvents[task]) >= 0);
}