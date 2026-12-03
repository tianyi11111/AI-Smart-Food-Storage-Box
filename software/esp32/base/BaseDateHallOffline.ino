#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

WebServer web(80);
Preferences settings;

String foodName;
String dueDate;
String todayDate;
String boxLine;
String temperature = "NA";
String pressure = "NA";
const int HISTORY_LIMIT = 6;
String historyName[HISTORY_LIMIT];
String historyDue[HISTORY_LIMIT];
String historyEnded[HISTORY_LIMIT];
int historyCount = 0;
unsigned long lastBoxAt = 0;
char currentLight = '?';
unsigned long lastLightSentAt = 0;

const char *AP_NAME = "Xianxu-Box";
const char *AP_PASSWORD = "ChangeMe123!";

bool leap(int year) {
  return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

long dateToDays(const String &value) {
  if (value.length() != 10 || value[4] != '-' || value[7] != '-') return -1;
  for (int i = 0; i < 10; ++i) {
    if (i != 4 && i != 7 && (value[i] < '0' || value[i] > '9')) return -1;
  }
  int year = value.substring(0, 4).toInt();
  int month = value.substring(5, 7).toInt();
  int day = value.substring(8, 10).toInt();
  if (year < 2020 || year > 2099 || month < 1 || month > 12) return -1;
  const int monthDays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
  int maximum = monthDays[month - 1] + (month == 2 && leap(year) ? 1 : 0);
  if (day < 1 || day > maximum) return -1;
  long total = 0;
  for (int y = 2020; y < year; ++y) total += leap(y) ? 366 : 365;
  for (int m = 1; m < month; ++m) total += monthDays[m - 1] + (m == 2 && leap(year) ? 1 : 0);
  return total + day - 1;
}

void sendLight(char value) {
  if (value == currentLight && millis() - lastLightSentAt < 3000) return;
  currentLight = value;
  lastLightSentAt = millis();
  Serial1.print("LED:");
  Serial1.println(value);
  Serial0.print("LED sent: ");
  Serial0.println(value);
}

long daysLeft() {
  long today = dateToDays(todayDate);
  long due = dateToDays(dueDate);
  return today < 0 || due < 0 ? 99999 : due - today;
}

void updateLight() {
  long days = daysLeft();
  char wanted = days == 99999 ? 'o' : days >= 2 ? 'g' : days == 1 ? 'y' : 'r';
  sendLight(wanted);
}

String jsonEscape(String value) {
  value.replace("\\", "\\\\");
  value.replace("\"", "\\\"");
  value.replace("\n", " ");
  value.replace("\r", " ");
  return value;
}

String stateJson() {
  long days = daysLeft();
  bool online = lastBoxAt && millis() - lastBoxAt < 5000;
  String output = "{\"name\":\"" + jsonEscape(foodName) + "\",\"due\":\"" + dueDate;
  output += "\",\"today\":\"" + todayDate + "\",\"days\":";
  output += days == 99999 ? "null" : String(days);
  output += ",\"light\":\"" + String(currentLight) + "\",\"online\":";
  output += online ? "true" : "false";
  output += ",\"temperature\":";
  output += online && temperature != "NA" ? temperature : "null";
  output += ",\"pressure\":";
  output += online && pressure != "NA" ? pressure : "null";
  output += "}";
  return output;
}

String historyJson() {
  String output = "[";
  for (int i = 0; i < historyCount; ++i) {
    if (i) output += ",";
    output += "{\"name\":\"" + jsonEscape(historyName[i]);
    output += "\",\"due\":\"" + historyDue[i];
    output += "\",\"ended\":\"" + historyEnded[i] + "\"}";
  }
  return output + "]";
}

void finishCurrentRecord() {
  if (foodName.isEmpty() || dueDate.isEmpty()) return;
  if (historyCount == HISTORY_LIMIT) {
    for (int i = 1; i < HISTORY_LIMIT; ++i) {
      historyName[i - 1] = historyName[i];
      historyDue[i - 1] = historyDue[i];
      historyEnded[i - 1] = historyEnded[i];
    }
    --historyCount;
  }
  historyName[historyCount] = foodName;
  historyDue[historyCount] = dueDate;
  historyEnded[historyCount] = todayDate;
  ++historyCount;
  settings.putInt("hcount", historyCount);
  for (int i = 0; i < historyCount; ++i) {
    settings.putString(("hn" + String(i)).c_str(), historyName[i]);
    settings.putString(("hd" + String(i)).c_str(), historyDue[i]);
    settings.putString(("he" + String(i)).c_str(), historyEnded[i]);
  }
}

void updateTodayFromPhone() {
  if (!web.hasArg("today")) return;
  String value = web.arg("today");
  if (dateToDays(value) < 0 || value == todayDate) return;
  todayDate = value;
  settings.putString("today", todayDate);
  updateLight();
}

#include "Page.h"

void setup() {
  Serial0.begin(115200);
  Serial1.begin(9600, SERIAL_8N1, 18, 17);
  settings.begin("xianxu", false);
  foodName = settings.getString("name", "");
  dueDate = settings.getString("due", "");
  todayDate = settings.getString("today", "");
  historyCount = constrain(settings.getInt("hcount", 0), 0, HISTORY_LIMIT);
  for (int i = 0; i < historyCount; ++i) {
    historyName[i] = settings.getString(("hn" + String(i)).c_str(), "");
    historyDue[i] = settings.getString(("hd" + String(i)).c_str(), "");
    historyEnded[i] = settings.getString(("he" + String(i)).c_str(), "");
  }
  updateLight();
  bool modeReady = WiFi.mode(WIFI_AP);
  bool apReady = WiFi.softAP(AP_NAME, AP_PASSWORD);
  Serial0.print("WiFi mode result: "); Serial0.println(modeReady ? "OK" : "FAILED");
  Serial0.print("WiFi AP result: "); Serial0.println(apReady ? "OK" : "FAILED");
  Serial0.print("WiFi mode: "); Serial0.println((int)WiFi.getMode());
  Serial0.print("AP MAC: "); Serial0.println(WiFi.softAPmacAddress());
  Serial0.print("Hotspot: "); Serial0.println(AP_NAME);
  Serial0.print("Open: http://"); Serial0.println(WiFi.softAPIP());
  web.on("/", HTTP_GET, []() { web.send_P(200, "text/html; charset=utf-8", PAGE); });
  web.on("/api/state", HTTP_GET, []() {
    updateTodayFromPhone();
    web.send(200, "application/json", stateJson());
  });
  web.on("/api/history", HTTP_GET, []() {
    web.send(200, "application/json", historyJson());
  });
  web.on("/api/record", HTTP_POST, []() {
    String name = web.arg("name"); name.trim();
    String due = web.arg("due");
    if (name.length() == 0 || name.length() > 40 || dateToDays(due) < 0) {
      web.send(400, "text/plain; charset=utf-8", "食材名称或日期无效"); return;
    }
    foodName = name; dueDate = due;
    settings.putString("name", foodName);
    settings.putString("due", dueDate);
    updateTodayFromPhone();
    updateLight();
    web.send(200, "application/json", stateJson());
  });
  web.on("/api/clear", HTTP_POST, []() {
    updateTodayFromPhone();
    finishCurrentRecord();
    foodName = ""; dueDate = "";
    settings.remove("name"); settings.remove("due");
    updateLight();
    web.send(200, "application/json", stateJson());
  });
  web.begin();
}

void loop() {
  web.handleClient();
  while (Serial1.available()) {
    char c = Serial1.read();
    if (c == '\n') {
      boxLine.trim();
      if (boxLine.startsWith("BOX,")) {
        int t = boxLine.indexOf("Temperature=");
        int p = boxLine.indexOf("Pressure=");
        if (t >= 0 && p > t) {
          temperature = boxLine.substring(t + 12, boxLine.indexOf(" C", t));
          pressure = boxLine.substring(p + 9, boxLine.indexOf(" kPa", p));
          temperature.trim(); pressure.trim();
          lastBoxAt = millis();
          Serial1.println("ACK from base");
          updateLight();
        }
      }
      boxLine = "";
    } else if (boxLine.length() < 180) boxLine += c;
    else boxLine = "";
  }
}
