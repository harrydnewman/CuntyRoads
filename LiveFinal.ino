#include <FastLED.h>
#include <Wire.h>
#include <Arduino_LSM6DS3.h>
#include <MIDIUSB.h>
#include <MIDIUSB_Defs.h>
#include <frequencyToNote.h>
#include <pitchToFrequency.h>
#include <pitchToNote.h>

bool countryRoadsPlaying = false;
bool sevenPlaying = false;
bool agPlaying = false;
bool basicPlaying = false;
bool mpePlaying = false;
bool clappingPlaying = false;
bool cowBellsPlaying = false;

#define COUNTRY_ROADS_BUTTON_PIN 7  //Plays track 1
#define SEVENOSEVEN_BUTTON_PIN 11   //Plays track 2
#define AG_BUTTON_PIN 12            //Plays track 3

#define BASICFINE_BUTTON_PIN 10  //Plays track 4
#define MPE_BUTTON_PIN 4         //Plays track 5
#define CLAPPING_BUTTON_PIN 2    //Plays track 6
#define COWBELLS_BUTTON_PIN 9
#define STOP_BUTTON_PIN 6  //Stops all Tracks




void noteOn(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOn = { 0x09, 0x90 | channel, pitch, velocity };
  MidiUSB.sendMIDI(noteOn);
}

void noteOff(byte channel, byte pitch, byte velocity) {
  midiEventPacket_t noteOff = { 0x08, 0x80 | channel, pitch, velocity };
  MidiUSB.sendMIDI(noteOff);
}


void controlChange(byte channel, byte control, byte value) {
  midiEventPacket_t event = { 0x0B, 0xB0 | channel, control, value };
  MidiUSB.sendMIDI(event);
}

void setup() {
  Serial.begin(9600);
  pinMode(COUNTRY_ROADS_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SEVENOSEVEN_BUTTON_PIN, INPUT_PULLUP);
  pinMode(AG_BUTTON_PIN, INPUT_PULLUP);
  pinMode(BASICFINE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(MPE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(CLAPPING_BUTTON_PIN, INPUT_PULLUP);
  pinMode(COWBELLS_BUTTON_PIN, INPUT_PULLUP);
  pinMode(STOP_BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  byte countryRoadsButtonState = digitalRead(COUNTRY_ROADS_BUTTON_PIN);
  byte sevenButtonState = digitalRead(SEVENOSEVEN_BUTTON_PIN);
  byte agButtonState = digitalRead(AG_BUTTON_PIN);
  byte basicFineButtonState = digitalRead(BASICFINE_BUTTON_PIN);
  byte mpeButtonState = digitalRead(MPE_BUTTON_PIN);
  byte clappingButtonState = digitalRead(CLAPPING_BUTTON_PIN);
  byte cowbellButtonState = digitalRead(COWBELLS_BUTTON_PIN);
  byte stopButtonState = digitalRead(STOP_BUTTON_PIN);

  // Serial.println(countryRoadsButtonState);


  if (countryRoadsButtonState == LOW) {
    // Serial.println("Button is pressed");
    if (countryRoadsPlaying == false) {
      countryRoadsPlaying = true;
      Serial.println("country Roads is Playing");
      controlChange(1, 1, 127);
    }
  }

  if (sevenButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (sevenPlaying == false) {
      sevenPlaying = true;
      Serial.println("Seven is Playing");
      controlChange(2, 1, 127);
    } else if (sevenPlaying == true) {
      sevenPlaying = false;
      Serial.println("Seven is Stopping");
      controlChange(2, 2, 127);
    }
    // }
    delay(3000);
  }

  if (agButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (agPlaying == false) {
      agPlaying = true;
      Serial.println("AG is Playing");
      controlChange(3, 1, 127);
    } else if (agPlaying == true) {
      agPlaying = false;
      Serial.println("AG is Stopping");
      controlChange(3, 2, 127);
    }
    // }
    delay(3000);
  }

  if (basicFineButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (basicPlaying == false) {
      basicPlaying = true;
      Serial.println("Basic is Playing");
      controlChange(4, 1, 127);
    } else if (basicPlaying == true) {
      basicPlaying = false;
      Serial.println("Basic is Stopping");
      controlChange(4, 2, 127);
    }
    // }
    delay(3000);
  }

  if (mpeButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (mpePlaying == false) {
      mpePlaying = true;
      Serial.println("MPE is Playing");
      controlChange(5, 1, 127);
    } else if (mpePlaying == true) {
      mpePlaying = false;
      Serial.println("MPE is Stopping");
      controlChange(5, 2, 127);
    }
    // }
    delay(3000);
  }

  if (clappingButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (clappingPlaying == false) {
      clappingPlaying = true;
      Serial.println("Clapping is Playing");
      controlChange(6, 1, 127);
    } else if (clappingPlaying == true) {
      clappingPlaying = false;
      Serial.println("Clapping is Stopping");
      controlChange(6, 2, 127);
    }
    // }
    delay(3000);
  }

  if (cowbellButtonState == LOW) {
    // if (countryRoadsPlaying == true) {
    if (cowBellsPlaying == false) {
      cowBellsPlaying = true;
      Serial.println("Cowbells is Playing");
      controlChange(7, 1, 127);
    } else if (cowBellsPlaying == true) {
      cowBellsPlaying = false;
      Serial.println("Cowbells is Stopping");
      controlChange(7, 2, 127);
    }
    delay(3000);
  }

  if (stopButtonState == LOW) {
    controlChange(8, 1, 127);
    Serial.println("Stopping");
    countryRoadsPlaying = false;
    sevenPlaying = false;
    agPlaying = false;
    basicPlaying = false;
    mpePlaying = false;
    clappingPlaying = false;
    cowBellsPlaying = false;
    delay(3000);
  }
}
