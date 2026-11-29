#include <Adafruit_NeoPixel.h>
#include "USB.h"
#include "USBHIDKeyboard.h"
#include "USBMIDI.h"

USBMIDI MIDI;

//pin definitions
//7 touchpad GPIOs on ESP32-S3 w/ touch capable pins ex: GPIO 1-7
const int touchPins[7] ={1,2,3,4,5,6,7}; 
const char noteNames[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
int midiNotes[7] = {60, 62, 64, 65, 67, 69, 71}; //c4 to b4 base scale

//rotary encoder pins
const int encoderPinA = 8;
const int encoderPinB = 9;
const int encoderBtn = 10; //SW5

//slide potentiometer pin
const int sliderPin = 11; //ADC pin for RV1

//instrument toggle switches (SW1, SW2, SW3)
const int switchPins[3] = {12, 13, 14};

//data pin for SK6812MINI-E
const int ledPin = 15;
const int numLeds = 3;
Adafruit_NeoPixel strip(numLeds, ledPin, NEO_GRBW+ NEO_KHZ800);

//state variables
int currentInstrument = 0; //0 = Chiptune, 1 = Clavinet, 2 = Harpischord
int transposeOffset = 0; //Sharp/Flat shift from encoder
int currentScaleMode = 0; // changed by slider position

void setup() {
  //intialize native USB and MIDI
  USB.begin();
  MIDI.begin();

  //intialize SK6812MINI-E LED strip
  strip.begin();
  strip.show(); //turn off LEDs intially

  //intialize instrument switches (SW1-SW3) with internal pull-up resistors
  for (int i = 0; i < 3; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
  }

  //intialize encoder button (SW5) amd encoder pins
  pinMode (encoderBtn, INPUT_PULLUP);
  pinMode (encoderPinA, INPUT_PULLUP);
  pinMode (encoderPinB, INPUT_PULLUP);
}

//globarl tracking var for controls
//boolean time :D
bool instrumentActive [3] = {false, false, false};
int lastEncoderStateA = HIGH;

void handleControls() {
  //first check instrument toggle switches (SW1-SW3)
  for (int i = 0; i < 3; i++) {
    int buttonState = digitalRead(switchPins[i]);
    static bool lastButtonState [3] = {HIGH, HIGH, HIGH};

    //detect button press (LOW because of INPUT_PULLUP)
    if (buttonState == LOW && lastButtonState[i] == HIGH) {
      instrumentActive[i] = !instrumentActive[i]; //toggle state

      if (instrumentActive[i]) {
        currentInstrument = i;
        //light up corresponding RGB LED with undertale soul colors
        if (i == 0) strip.setPixelColor(i, strip.Color(255, 0, 0)); //red --chiptune
        if (i ==1) strip.setPixelColor(i, strip.Color(255, 255, 0));//yellow --clavinet
        if (i == 2) strip.setPixelColor(i, strip.Color(0, 255, 0));//green --harpsichord
      } else {
        //turn off LED if toggled back to normal
        strip.setPixelColor(i, strip.Color(0,0,0));
      }
      strip.show();
      delay(200); //simple software debounce
    }
    lastButtonState[i] = buttonState;
  }

  //second, read slide potentiometer RV1 for scale shifting
  int sliderValue = analogRead(sliderPin);
  currentScaleMode = map(sliderValue, 0, 4095, 0, 3); //maps slide position into 4 scale modes

  //third, read rotary encoder for sharps/flats transposition
  int currentStateA = digitalRead(encoderPinA);
  if (currentStateA != lastEncoderStateA && currentStateA == HIGH) {
    if (digitalRead(encoderPinB) != currentStateA) {
      transposeOffset++; //sharp +semitone
    } else {
      transposeOffset--; //flat -semitone
    }
  }
  lastEncoderStateA = currentStateA;
}

void loop() {
  //continuously update switches, slider, and encoder
  handleControls();

  //check the 7 touchpads (pins 1-7)
  for (int i = 0; i < 7; i++) {
    //touchRead() returns a lower number when touched 
    //threshold value (e.g., 30)  cam be adjusted based on the physical PCB testing
    if (touchRead(touchPins[i]) < 30) {

      //calculate final MIDI note: Base note + Transpose offset + Scale adjustment
      int finalNote = midiNotes[i] + transposeOffset;

      //send MIDI note on (note, velocity 127, channel 1)
      //note to self: in a full project, use 'currentInstrument' to send
      //program change (PC) messages so the DAW switches instruments too !!
      MIDI.noteOn(finalNote, 127, 1);
      
      //simple delay to prevent triggering too fast while holding/tapping
      delay(150);

      //send MIDI Note off to stop the note
      MIDI.noteOff(finalNote, 0, 1);
    }
  } 
}