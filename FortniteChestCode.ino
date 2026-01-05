#include <FastLED.h>

#define BRIGHTNESS 75
#define LED_TYPE WS2811
#define COLOR_ORDER GRB
#define UP_PER_SEC 100

const int blueLED = 2;
const int insideStrip = 4;
const int bottomStrip = 6;
const int IRSensor = 8;

const int numIn = 60;
const int numOut = 119; 

CRGB ledsIn[numIn];
CRGB ledsOut[numOut];

CRGBPalette16 curPal;
TBlendType curBlend;

extern const TProgmemPalette16 myPattern;
extern const TProgmemPalette16 black;
void setup() {
  // put your setup code here, to run once:
  delay(3000); // power-up safety delay
  FastLED.addLeds<LED_TYPE, insideStrip, COLOR_ORDER>(ledsIn, numIn).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<LED_TYPE, bottomStrip, COLOR_ORDER>(ledsOut, numOut).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);
  curPal = myPattern;
  curBlend = LINEARBLEND;

  pinMode(IRSensor, INPUT);
  pinMode(blueLED, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  static uint8_t startIndex = 0;
  startIndex++;

  if(digitalRead(IRSensor) == HIGH){ //if it senses no object, make black
    curPal = black;
    digitalWrite(blueLED, LOW);
  }
  else if(digitalRead(IRSensor) == LOW){
    curPal = myPattern;  
    digitalWrite(blueLED, HIGH);
  }
  FillLEDsFromPaletteColors1(startIndex, numIn);
  FillLEDsFromPaletteColors2(startIndex, numOut);

  FastLED.show();
  FastLED.delay(1000/UP_PER_SEC);
}

void FillLEDsFromPaletteColors1(uint8_t colorIndex, int NUM_LEDS){
  uint8_t bright = 255;
  for(int i = 0; i < NUM_LEDS; i++){
    ledsIn[i] = ColorFromPalette(curPal, colorIndex, bright, curBlend);
    colorIndex+=3;
  }
}

void FillLEDsFromPaletteColors2(uint8_t colorIndex, int NUM_LEDS){
  uint8_t bright = 255;
  for(int i = 0; i < NUM_LEDS; i++){
    ledsOut[i] = ColorFromPalette(curPal, colorIndex, bright, curBlend);
    colorIndex+=3;
  }
}


// Color palettes
const TProgmemPalette16 myPattern PROGMEM ={
  CRGB::DarkBlue,
  CRGB::MediumBlue,
  CRGB::Blue,
  CRGB::CornflowerBlue,
  CRGB::DodgerBlue,
  CRGB::DeepSkyBlue,
  CRGB::LightSkyBlue,
  CRGB::PaleTurquoise,

  CRGB::PaleTurquoise,
  CRGB::LightSkyBlue,
  CRGB::DeepSkyBlue,
  CRGB::DodgerBlue,
  CRGB::CornflowerBlue,
  CRGB::Blue,
  CRGB::MediumBlue,
  CRGB::DarkBlue,
};
const TProgmemPalette16 black PROGMEM ={
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,

  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
  CRGB::Black,
};