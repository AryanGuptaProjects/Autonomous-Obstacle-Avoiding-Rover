FOR MOTORS

   M1        M2
red black red black

1. D5 --> IN1
   D6 --> IN2





FOR HC05

1.  D2 --> Tx
    D3 --> Rx
    5V --> 5V
    GND --> GND


FOR BATTERY

+ve --> Vin
-ve --> GND



CODE:
#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3);

char cmd;

// Motor pins
#define LEFT_MOTOR 5
#define RIGHT_MOTOR 6

void setup() {

  Serial.begin(9600);
  BT.begin(9600);

  pinMode(LEFT_MOTOR, OUTPUT);
  pinMode(RIGHT_MOTOR, OUTPUT);

  stopCar();
}

void loop() {

  if (BT.available()) {

    cmd = BT.read();

    Serial.println(cmd);

    switch(cmd) {

      case 'F':
      case 'f':
        forward();
        break;

      case 'L':
      case 'l':
        left();
        break;

      case 'R':
      case 'r':
        right();
        break;

      case 'B':
      case 'b':
        stopCar();
        break;
    }
  }
}

// Forward
void forward() {

  digitalWrite(LEFT_MOTOR, HIGH);
  digitalWrite(RIGHT_MOTOR, HIGH);
}

// Left
void left() {

  digitalWrite(LEFT_MOTOR, HIGH);
  digitalWrite(RIGHT_MOTOR, LOW);
}

// Right
void right() {

  digitalWrite(LEFT_MOTOR, LOW);
  digitalWrite(RIGHT_MOTOR, HIGH);
}

// Stop
void stopCar() {

  digitalWrite(LEFT_MOTOR, LOW);
  digitalWrite(RIGHT_MOTOR, LOW);
}