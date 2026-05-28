#include <Servo.h>

Servo servo;

const int trigpin = 9;
const int echopin = 10;

int D4 = 4; // right motor
int D5 = 5; // left motor

long duration;
int distance;

void setup() {

  servo.attach(11);

  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);

  pinMode(D4, OUTPUT);
  pinMode(D5, OUTPUT);

  Serial.begin(9600);

  servo.write(90);

  delay(1000);
}

void loop() {

  distance = ReadDistance();

  Serial.print("Front Distance: ");
  Serial.println(distance);

  if (distance > 30) {

    MoveForward();
  }

  else {

    StopRover();

    delay(300);

    int LeftDistance = 0;
    int RightDistance = 0;

    // servo left turning
    servo.write(0);
    delay(700);

    LeftDistance = ReadDistance();

    Serial.print("Left Distance: ");
    Serial.println(LeftDistance);

    // servo right turning
    servo.write(180);
    delay(700);

    RightDistance = ReadDistance();

    Serial.print("Right Distance: ");
    Serial.println(RightDistance);

    // servo straight align
    servo.write(90);
    delay(500);



    // CASES FOR OBSTACLEs
  
    //Both sides blocked
    if (LeftDistance < 40 && RightDistance < 40) {

      Serial.println("No path available");

      StopRover();

      delay(1000);
    }




    // both sides open
    else if (LeftDistance >= 40 && RightDistance >= 40) {

      randomSeed(analogRead(A0));

      int x = random(0, 2);

      if (x == 0) {

        TurnLeft();
      }

      else {

        TurnRight();
      }
    }




    // left turning
    else if (LeftDistance > RightDistance) {

      TurnLeft();
    }




    // right turning
    else {

      TurnRight();
    }
  }
}






int ReadDistance() {

  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigpin, LOW);

  duration = pulseIn(echopin, HIGH);

  distance = duration * 0.034 / 2;

  return distance;
}






void MoveForward() {

  digitalWrite(D4, HIGH);
  digitalWrite(D5, HIGH);
}






void StopRover() {

  digitalWrite(D4, LOW);
  digitalWrite(D5, LOW);
}






void TurnLeft() {

  digitalWrite(D4, LOW);
  digitalWrite(D5, HIGH);

  delay(1500);

  StopRover();

  delay(200);
}






void TurnRight() {

  digitalWrite(D4, HIGH);
  digitalWrite(D5, LOW);

  delay(1500);

  StopRover();

  delay(200);
}