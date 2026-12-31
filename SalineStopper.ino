#include <WiFi.h>
#include <WebServer.h>

#define STEP_PIN     26
#define DIR_PIN      27
#define ENABLE_PIN   25
#define LIMIT_SWITCH 33     // bottom switch: NO -> 33, COM -> GND
#define EMPTY_PIN    34     // saline empty signal (HIGH = empty)

const bool USE_EMPTY_SIGNAL = false;  // detector connect chesaka true
const long MAX_UP_STEPS = 1000;       // paiki entha varaku vellali

WebServer server(80);
int motion = 0;             // 1 = down, -1 = up, 0 = stop
long pos = 0;               // bottom nunchi steps
unsigned long lastStep = 0, emptySince = 0;
bool timing = false, handled = false;

void stopMotor() {
  motion = 0;
  digitalWrite(ENABLE_PIN, HIGH);
}

void startMotor(int m) {
  motion = m;
  digitalWrite(DIR_PIN, m == 1 ? HIGH : LOW);   // HIGH = downward
  digitalWrite(ENABLE_PIN, LOW);
}

void reply() { server.send(200, "text/plain", "OK"); }

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(LIMIT_SWITCH, INPUT_PULLUP);
  pinMode(EMPTY_PIN, INPUT);
  digitalWrite(STEP_PIN, LOW);
  stopMotor();

  WiFi.softAP("SalineStopper", "saline1234");
  server.on("/",     reply);
  server.on("/cw",   []() { startMotor(1);  reply(); });  // down
  server.on("/ccw",  []() { startMotor(-1); reply(); });  // up
  server.on("/stop", []() { stopMotor();    reply(); });
  server.begin();
}

void loop() {
  server.handleClient();

  if (USE_EMPTY_SIGNAL) {
    if (digitalRead(EMPTY_PIN) == HIGH) {
      if (!timing) { timing = true; emptySince = millis(); }
      if (!handled && millis() - emptySince >= 2000) {
        handled = true;
        startMotor(1);
      }
    } else {
      timing = false;
      handled = false;
    }
  }

  if (motion == 0) return;

  if (motion == 1 && digitalRead(LIMIT_SWITCH) == LOW) {
    pos = 0;
    stopMotor();
    return;
  }
  if (motion == -1 && pos >= MAX_UP_STEPS) {
    stopMotor();
    return;
  }

  if (micros() - lastStep >= 3000) {
    lastStep = micros();
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(5);
    digitalWrite(STEP_PIN, LOW);
    pos += (motion == 1) ? -1 : 1;
  }
}
