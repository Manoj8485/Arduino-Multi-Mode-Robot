#include <IRremote.h>
#include <Servo.h>

// --- Pin Definitions ---
#define Echo A0
#define Trig A1
#define ENA 6
#define ENB 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define RECV_PIN 13
#define SERVO 12

// --- IR Remote Button Codes ---
#define KEY_2     16718055
#define KEY_4     16716015
#define KEY_6     16734885
#define KEY_8     16730805
#define KEY_5     16726215
#define KEY_CH1   16753245
#define KEY_CH2   16736925
#define KEY_CH3   16769565

// --- Mode Definitions ---
#define MOVE_MODE 10
#define OBSTACLES_MODE 11
#define FOLLOW_MODE 12  // Previously line-tracking mode

#define FORWARD 2
#define BACK 8
#define LEFT 4
#define RIGHT 6
#define STOP 5

// --- Global Variables ---
int carSpeed = 150;
int rightDistance = 0, leftDistance = 0, middleDistance = 0;
int Mode = MOVE_MODE;
int Direction = STOP;

unsigned long recvTime;

IRrecv irrecv(RECV_PIN);
decode_results results;
Servo myservo;

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn();

  pinMode(Echo, INPUT);
  pinMode(Trig, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  myservo.attach(SERVO);
  myservo.write(90);  // Center
}

void loop() {
  recvData();
  moveMode();
  obstaclesMode();
  objectFollowMode();
}

// ------------------- Movement Modes -------------------

void moveMode() {
  if (Mode == MOVE_MODE) {
    carSpeed = 150;
    switch (Direction) {
      case FORWARD: forward(); break;
      case BACK: back(); break;
      case LEFT: left(); break;
      case RIGHT: right(); break;
      case STOP: stop(); break;
    }
    if (millis() - recvTime >= 500) {
      Direction = STOP;
      recvTime = millis();
    }
  }
}

void obstaclesMode() {
  if (Mode == OBSTACLES_MODE) {
    carSpeed = 100;
    myservo.write(90);
    delay(500);
    middleDistance = getDistance();

    if (middleDistance <= 50) {
      stop();
      delay(500);

      myservo.write(10);
      delay(1000);
      rightDistance = getDistance();

      delay(500);
      myservo.write(90);
      delay(1000);

      myservo.write(180);
      delay(1000);
      leftDistance = getDistance();

      delay(500);
      myservo.write(90);
      delay(1000);

      if (rightDistance > leftDistance) {
        right();
        delay(360);
      } else if (rightDistance < leftDistance) {
        left();
        delay(360);
      } else if (rightDistance <= 40 || leftDistance <= 40) {
        back();
        delay(180);
      } else {
        forward();
      }
    } else {
      forward();
    }
  }
}

void objectFollowMode() {
  if (Mode == FOLLOW_MODE) {
    carSpeed = 120;
    middleDistance = getDistance();
    Serial.print("Distance: ");
    Serial.println(middleDistance);

    if (middleDistance > 15 && middleDistance <= 40) {
      forward();
    } else if (middleDistance <= 15 && middleDistance > 10) {
      stop();
    } else if (middleDistance <= 10 && middleDistance > 0) {
      back();
      delay(200);
      stop();
    } else {
      stop();  // No object detected
    }
  }
}

// ------------------- Helper Functions -------------------

void recvData() {
  if (irrecv.decode(&results)) {
    recvTime = millis();
    switch (results.value) {
      case KEY_2: Direction = FORWARD; break;
      case KEY_4: Direction = LEFT; break;
      case KEY_6: Direction = RIGHT; break;
      case KEY_8: Direction = BACK; break;
      case KEY_5: Direction = STOP; break;
      case KEY_CH1: Mode = MOVE_MODE; stop(); Serial.println("MOVE_MODE"); delay(1000); break;
      case KEY_CH2: Mode = OBSTACLES_MODE; stop(); Serial.println("OBSTACLE_AVOIDANCE_MODE"); delay(1000); break;
      case KEY_CH3: Mode = FOLLOW_MODE; stop(); Serial.println("OBJECT_FOLLOWING_MODE"); delay(1000); break;
    }
    irrecv.resume();
  }
}

int getDistance() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(2);
  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trig, LOW);
  return (int)pulseIn(Echo, HIGH) / 58;
}

// ------------------- Motor Control -------------------

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  Serial.println("Forward");
}

void back() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  Serial.println("Back");
}

void left() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  Serial.println("Left");
}

void right() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  Serial.println("Right");
}

void stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  Serial.println("Stop");
}
