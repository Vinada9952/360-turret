#include <Arduino.h>
#include <IRremote.hpp>
#include <Servo.h>

#define left 0x8
#define right 0x5A
#define up 0x18
#define down 0x52
#define ok 0x1C
#define cmd1 0x45
#define cmd2 0x46
#define cmd3 0x47
#define cmd4 0x44
#define cmd5 0x40
#define cmd6 0x43
#define cmd7 0x7
#define cmd8 0x15
#define cmd9 0x9
#define cmd0 0x19
#define star 0x16
#define hashtag 0xD

class IRReceiver {
public:
  void attach(int pin) {
    IrReceiver.begin(pin, ENABLE_LED_FEEDBACK);
  }
  int getCommand() {
    if (IrReceiver.decode()) {

      IrReceiver.printIRResultShort(&Serial);
      IrReceiver.printIRSendUsage(&Serial);
      if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
        IrReceiver.printIRResultRawFormatted(&Serial, true);
      }
      IrReceiver.resume();
      int command = IrReceiver.decodedIRData.command;
      return command;
    } else {
      return 0;
    }
  }
};

Servo yaw;
Servo pitch;
Servo roll;
IRReceiver antenna;


int pitchp = 100;
int pmax = 150;
int pmin = 33;

int piton = 0;

void oneshot() {
  roll.write(180);
  delay(300);
  roll.write(90);
}

void allshot() {
  roll.write(180);
  delay(1800);
  roll.write(90);
}

void moveup() {
  if (pitchp + 8 < pmax) {
    pitchp = pitchp + 8;
    pitch.write(pitchp);
  }
}

void movedown() {
  if (pitchp - 8 > pmin) {
    pitchp = pitchp - 8;
    pitch.write(pitchp);
  }
}

void moveright() {
  yaw.write(0);
  delay(150);
  yaw.write(90);
}

void moveleft() {
  yaw.write(180);
  delay(150);
  yaw.write(90);
}

void do_yes() {
  Serial.println("gna");
  for (int i = 0; i < 3; i = i + 1) {
    moveup();
    moveup();
    delay(250);
    movedown();
    movedown();
    delay(250);
  }
}

void do_no() {
  for (int i = 0; i < 3; i = i + 1) {
    moveright();
    delay(100);
    moveleft();
    delay(100);
  }
}

void shot360() {
}

void setup() {
  Serial.begin(9600);
  yaw.attach(10);
  pitch.attach(11);
  roll.attach(12);
  antenna.attach(9);

  yaw.write(90);
  pitch.write(100);
  roll.write(90);
}


void loop() {
  piton = antenna.getCommand();
  if (piton == star) {
    allshot();
  } else if (piton == ok) {
    oneshot();
  } else if (piton == up) {
    moveup();
  } else if (piton == down) {
    movedown();
  } else if (piton == right) {
    moveright();
  } else if (piton == left) {
    moveleft();
  } else if (piton == cmd1) {
    do_yes();
  } else if (piton == cmd2) {
    do_no();
  } else if (piton == cmd3) {
    for (int i = 0; i < 6; i = i + 1) {
      yaw.write(180);
      delay(215da);
      yaw.write(90);
      delay(100);
      oneshot();
    }
  }
}