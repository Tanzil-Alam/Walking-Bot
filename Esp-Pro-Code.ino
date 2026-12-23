#include <Servo.h>

// Servo pins
const int PIN_LEFT_LEG   = 2;
const int PIN_RIGHT_LEG  = 3;
const int PIN_LEFT_FOOT  = 4;
const int PIN_RIGHT_FOOT = 5;
const int PIN_BUZZER     = 13;

// Ultrasonic sensor pins
const int PIN_TRIG = 8;
const int PIN_ECHO = 9;

// Obstacle / hand detection settings
const bool AUTO_STOP_ON_OBSTACLE = false;
const long OBSTACLE_CM = 18;
const unsigned long BEEP_COOLDOWN_MS = 350;

// Direction flip toggle (set true if W/S are swapped on your build)
const bool INVERT_WALK_DIR = true;

// Per-servo polarity (+1 or -1) if any servo horn is mirrored
const int dirLeftLeg   = 1;
const int dirRightLeg  = 1;
const int dirLeftFoot  = 1;
const int dirRightFoot = 1;

// Faster, wider 1-motor stride settings
const int LEG_AMP       = 28;
const int FOOT_AMP      = 22;
const int MOVE_WAIT_MS  = 120;
const int STEP_PAUSE_MS = 0;

// Trim offsets
int trimLeftLeg   = 0;
int trimRightLeg  = 0;
int trimLeftFoot  = 0;
int trimRightFoot = 0;

enum ServoId : uint8_t {
  SRV_LL = 0,
  SRV_RL = 1,
  SRV_LF = 2,
  SRV_RF = 3,
  SRV_COUNT = 4
};

Servo servoObj;
const int servoPins[SRV_COUNT] = {
  PIN_LEFT_LEG, PIN_RIGHT_LEG, PIN_LEFT_FOOT, PIN_RIGHT_FOOT
};
int curAngles[SRV_COUNT] = {90, 90, 90, 90};
int activeServo = -1;

bool autoDistance = true;
bool walking      = true;  // Auto-starts W on boot
int  walkDir      = 1;
unsigned long lastDistanceMs = 0;
unsigned long lastBeepMs     = 0;
const unsigned long DISTANCE_INTERVAL_MS = 250;

void detachAll() {
  if (servoObj.attached()) {
    servoObj.detach();
  }
  activeServo = -1;
}

// Moves ONLY ONE servo quickly, then detaches it immediately
void moveOnlyOne(ServoId id, int targetAngle) {
  targetAngle = constrain(targetAngle, 0, 180);
  if (curAngles[id] == targetAngle) return;

  detachAll();

  servoObj.write(targetAngle);
  servoObj.attach(servoPins[id]);
  activeServo = id;

  int travelDeg = abs(targetAngle - curAngles[id]);
  int waitMs = max(45, min(MOVE_WAIT_MS, travelDeg * 3 + 25));
  delay(waitMs);

  curAngles[id] = targetAngle;
  detachAll();
}

void homePoseOneByOne() {
  moveOnlyOne(SRV_LF, 90 + trimLeftFoot);
  moveOnlyOne(SRV_RF, 90 + trimRightFoot);
  moveOnlyOne(SRV_LL, 90 + trimLeftLeg);
  moveOnlyOne(SRV_RL, 90 + trimRightLeg);
}

void setAllOneByOne(int angle) {
  angle = constrain(angle, 0, 180);
  moveOnlyOne(SRV_LF, angle);
  moveOnlyOne(SRV_RF, angle);
  moveOnlyOne(SRV_LL, angle);
  moveOnlyOne(SRV_RL, angle);
}

long readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH, 20000);
  if (duration == 0) return -1;
  return duration / 58;
}

void checkHandAndBeep(long dist) {
  if (dist > 0 && dist < OBSTACLE_CM) {
    if (millis() - lastBeepMs >= BEEP_COOLDOWN_MS) {
      lastBeepMs = millis();
      tone(PIN_BUZZER, 1200, 100);
    }
  }
}

// Tighter 1-motor-at-a-time walk cycle: tilt -> push -> tilt -> pull
void singleMotorWalkCycle(int dir) {
  int d = INVERT_WALK_DIR ? -dir : dir;

  // 1. Shift weight left
  moveOnlyOne(SRV_LF, 90 + trimLeftFoot  + (dirLeftFoot  * FOOT_AMP));
  moveOnlyOne(SRV_RF, 90 + trimRightFoot + (dirRightFoot * FOOT_AMP));
  if (STEP_PAUSE_MS > 0) delay(STEP_PAUSE_MS);
  if (Serial.available() > 0) return;

  // 2. Swing both legs forward (one at a time)
  moveOnlyOne(SRV_LL, 90 + trimLeftLeg   + (d * dirLeftLeg  * LEG_AMP));
  moveOnlyOne(SRV_RL, 90 + trimRightLeg  + (d * dirRightLeg * LEG_AMP));
  if (STEP_PAUSE_MS > 0) delay(STEP_PAUSE_MS);
  if (Serial.available() > 0) return;

  // 3. Shift weight right
  moveOnlyOne(SRV_LF, 90 + trimLeftFoot  - (dirLeftFoot  * FOOT_AMP));
  moveOnlyOne(SRV_RF, 90 + trimRightFoot - (dirRightFoot * FOOT_AMP));
  if (STEP_PAUSE_MS > 0) delay(STEP_PAUSE_MS);
  if (Serial.available() > 0) return;

  // 4. Swing both legs back (one at a time)
  moveOnlyOne(SRV_LL, 90 + trimLeftLeg   - (d * dirLeftLeg  * LEG_AMP));
  moveOnlyOne(SRV_RL, 90 + trimRightLeg  - (d * dirRightLeg * LEG_AMP));
  if (STEP_PAUSE_MS > 0) delay(STEP_PAUSE_MS);
}

void printHelp() {
  Serial.println(F("=== Otto Auto-Walk (1-Motor Fast) ==="));
  Serial.println(F("  W / S / STOP : Forward / back / stop"));
  Serial.println(F("  L, R, LF, RF, ALL <0-180> : Move & detach"));
  Serial.println(F("  H : Home | OFF : Detach all | D : Dist | A : Auto dist"));
}

void handleCommand(String cmd) {
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.length() == 0) return;

  if (cmd == "STOP") {
    walking = false;
    homePoseOneByOne();
    Serial.println(F("STOPPED (homed & detached)"));
    return;
  }
  if (cmd == "OFF") {
    walking = false;
    detachAll();
    Serial.println(F("ALL DETACHED (0 active)"));
    return;
  }
  if (cmd == "W") {
    walkDir = 1;
    walking = true;
    Serial.println(F("Walk FORWARD"));
    return;
  }
  if (cmd == "S") {
    walkDir = -1;
    walking = true;
    Serial.println(F("Walk BACKWARD"));
    return;
  }
  if (cmd == "H") {
    walking = false;
    homePoseOneByOne();
    Serial.println(F("OK: Home (detached)"));
    return;
  }
  if (cmd == "D") {
    long dist = readDistanceCm();
    Serial.print(F("Distance: "));
    if (dist < 0) Serial.println(F("out of range"));
    else { Serial.print(dist); Serial.println(F(" cm")); }
    return;
  }
  if (cmd == "A") {
    autoDistance = !autoDistance;
    Serial.print(F("Auto distance: "));
    Serial.println(autoDistance ? F("ON") : F("OFF"));
    return;
  }
  if (cmd == "?" || cmd == "HELP") {
    printHelp();
    return;
  }

  int spaceIdx = cmd.indexOf(' ');
  if (spaceIdx < 0) {
    Serial.println(F("Unknown command."));
    return;
  }

  walking = false;
  String motor = cmd.substring(0, spaceIdx);
  int angle = constrain(cmd.substring(spaceIdx + 1).toInt(), 0, 180);

  if (motor == "L")        { moveOnlyOne(SRV_LL, angle); Serial.println(F("OK L")); }
  else if (motor == "R")   { moveOnlyOne(SRV_RL, angle); Serial.println(F("OK R")); }
  else if (motor == "LF")  { moveOnlyOne(SRV_LF, angle); Serial.println(F("OK LF")); }
  else if (motor == "RF")  { moveOnlyOne(SRV_RF, angle); Serial.println(F("OK RF")); }
  else if (motor == "ALL") { setAllOneByOne(angle);      Serial.println(F("OK ALL")); }
  else Serial.println(F("Unknown motor."));
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  detachAll();
  homePoseOneByOne();
  tone(PIN_BUZZER, 1000, 120);
  delay(200);

  Serial.println(F("BOOT OK - Auto Walk ON"));
  printHelp();
}

void loop() {
  if (Serial.available() > 0) {
    handleCommand(Serial.readStringUntil('\n'));
  }

  if (walking) {
    long dist = readDistanceCm();
    checkHandAndBeep(dist);

    if (AUTO_STOP_ON_OBSTACLE && dist > 0 && dist < OBSTACLE_CM) {
      walking = false;
      homePoseOneByOne();
      Serial.println(F("Obstacle detected -> STOPPED"));
    } else {
      singleMotorWalkCycle(walkDir);
    }
  }

  if (autoDistance && (millis() - lastDistanceMs >= DISTANCE_INTERVAL_MS)) {
    lastDistanceMs = millis();
    long dist = readDistanceCm();
    checkHandAndBeep(dist);
    Serial.print(F("DIST: "));
    if (dist < 0) Serial.println(F("TIMEOUT"));
    else { Serial.print(dist); Serial.println(F(" cm")); }
  }
}
