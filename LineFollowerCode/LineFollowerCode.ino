// ================= TB6612FNG MOTOR DRIVER =================
#define PWMA 5
#define AIN1 7
#define AIN2 8
#define PWMB 6
#define BIN1 9
#define BIN2 10
#define STBY 4

// ================= SENSORS =================
// A4 = LEFTMOST, A0 = RIGHTMOST
const int sensorPins[5] = {A4, A3, A2, A1, A0};
int s[5];

// ================= SPEED SETTINGS =================
int baseSpeed = 240;
int turnSpeed = 240;

// ================= PID =================
float Kp = 0.15;
float Kd = 4.0;
float lastError = 0;

// ================= MEMORY =================
// -1 = LEFT, 1 = RIGHT
int lastDir = 0;

/* ================= FIX #1 =================
   stopStartTime was USED but NEVER DECLARED.
   This caused the compilation error.
   Correct type for millis() timing is unsigned long.
*/
unsigned long stopStartTime = 0;   // <-- FIXED

// ================= MOTOR CONTROL =================
void setMotor(int L, int R) {
  if (L >= 0) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
  } else {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    L = -L;
  }

  if (R >= 0) {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
  } else {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    R = -R;
  }

  analogWrite(PWMA, constrain(L, 0, 255));
  analogWrite(PWMB, constrain(R, 0, 255));
}

// ================= SETUP =================
void setup() {
  for (int i = 0; i < 5; i++) pinMode(sensorPins[i], INPUT);

  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, HIGH);
}

// ================= LOOP =================
void loop() {

  int blackCount = 0;

  // -------- 1. READ SENSORS --------
  for (int i = 0; i < 5; i++) {
    if (digitalRead(sensorPins[i]) == LOW) s[i] = 1000;
    else s[i] = 0;

    if (s[i] > 500) blackCount++;
  }

  // -------- 2. FINISH BLOCK LOGIC --------
  if (blackCount >= 5) {

    if (stopStartTime == 0) {
      stopStartTime = millis();
    }

    if (millis() - stopStartTime > 500) {
      setMotor(180,180);
      delay(100);
      setMotor(0, 0);
      while (true) { setMotor(0, 0); }
    }

    setMotor(baseSpeed, baseSpeed);
    return;
  }
  else {
    stopStartTime = 0;
  }

  // -------- 3. WEIGHTED POSITION --------
  long weightedSum = 0;
  long sumValues = 0;

  for (int i = 0; i < 5; i++) {
    weightedSum += (long)s[i] * (i * 1000);
    sumValues += s[i];
  }

  // -------- 4. UPDATE MEMORY --------
  if (sumValues > 0) {
    float position = weightedSum / sumValues;
    if (position < 1500) lastDir = -1;
    else if (position > 2500) lastDir = 1;
  }
  // -------- 5. SHARP CORNER PRIORITY --------
  if(blackCount>=3 &&(s[4]==0||s[0]==0)){
  if (s[0] == 1000 && s[1] == 1000 && s[4] == 0) {
    lastDir = -1;
    setMotor(-180, 180);
    return;
  }

  if (s[4] == 1000 && s[3] == 1000 && s[0] == 0) {
    lastDir = 1;
    setMotor(180, -180);
    return;
  }
  }

  // -------- 4.5 JUNCTION PRIORITY LOGIC --------
  // Priority: RIGHT > STRAIGHT > LEFT
  if(blackCount>=3 &&(s[4]==1000 || s[0]==1000) && s[2] == 1000){
    // RIGHT available
    if (s[4] == 1000 || s[3] == 1000) {
      lastDir = 1;
      setMotor(turnSpeed, -turnSpeed);
      delay(200);
      return;
    }

    // STRAIGHT available
    if (s[2] == 1000) {
      setMotor(baseSpeed, baseSpeed);
      delay(200);
      return;
    }

    // LEFT available
    if (s[0] == 1000 || s[1] == 1000) {
      lastDir = -1;
      setMotor(-turnSpeed, turnSpeed);
      delay(200);
      return;
    }
  }

  

  // -------- 6. LOST LINE RECOVERY --------
  if (blackCount == 0) {
    if (lastDir == -1) setMotor(-180, 180);
    else setMotor(180, -180);
    return;
  }

  // -------- 7. PID LINE FOLLOW --------
  float position = weightedSum / sumValues;
  float error = position - 2000;

  float correction = (Kp * error) + (Kd * (error - lastError));
  lastError = error;

  correction = constrain(correction, -255, 255);

  setMotor(baseSpeed + correction, baseSpeed - correction);
}void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
