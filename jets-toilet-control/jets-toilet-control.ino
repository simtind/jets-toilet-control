#include <Adafruit_NeoPixel.h>

constexpr int OUT5 = 5;
constexpr int OUT6 = 6;

constexpr int IN2 = A2;
constexpr int IN3 = A3;

constexpr int RELAY1 = 4;
constexpr int RELAY2 = 7;
constexpr int RELAY3 = 8;
constexpr int RELAY4 = 12;


constexpr int FLUSH_RELAY = RELAY3;
constexpr int FILL_RELAY = RELAY4;

constexpr int BUTTON_IN = IN2;
constexpr int FILLTIME_IN = IN3;

Adafruit_NeoPixel rgbled(1, OUT5, NEO_RGB + NEO_KHZ800);

enum State
{
  IDLE,
  FLUSHING,
  WAITING,
  FILLING,
} state = State::IDLE;

unsigned long flush_hold = 0;
unsigned long fill_start = 0;
unsigned long fill_end = 0;
unsigned long fill_time = 0;
constexpr unsigned long fill_delay = 500;
constexpr unsigned long fill_min_time = 1000;
constexpr unsigned long fill_max_time = 6000;
constexpr unsigned long flush_min_time = 1000;

static const uint32_t red = rgbled.Color(20,0,0);
static const uint32_t green = rgbled.Color(0,20,0);
static const uint32_t blue = rgbled.Color(0,0,20);

void rgb_set(uint32_t color)
{
    rgbled.setPixelColor(0, color);
    rgbled.show();
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);
  
  pinMode(IN2, INPUT_PULLUP);
  pinMode(IN3, INPUT);
  
  pinMode(OUT5, OUTPUT);
  pinMode(OUT6, OUTPUT);

  rgbled.begin();
  rgb_set(green);
}

void loop() {
  // put your main code here, to run repeatedly:

  if (state == State::IDLE && digitalRead(BUTTON_IN) == 0)
  {
    state = State::FLUSHING;
    Serial.println("Flushing");
    digitalWrite(FLUSH_RELAY, HIGH);
    rgb_set(red);
    flush_hold = millis() + flush_min_time;
  }

  else if (state == State::FLUSHING && flush_hold < millis() && digitalRead(BUTTON_IN) == 1)
  {
    state = State::WAITING;
    Serial.println("Waiting");
    digitalWrite(FLUSH_RELAY, LOW);

    fill_start = millis() + fill_delay;
  }

  else if (state == State::WAITING && fill_start < millis())
  {
    state = State::FILLING;
    Serial.println("Filling");
    digitalWrite(FILL_RELAY, HIGH);
    rgb_set(blue);

    // 
    fill_time = map(analogRead(FILLTIME_IN), 0, 1023, fill_min_time, fill_max_time);
    Serial.print("Filling for ");
    Serial.print(fill_time);
    Serial.println(" milliseconds");
    fill_end = millis() + fill_time;
  }

  else if (state == State::FILLING && fill_end < millis())
  {
    Serial.println("Done");
    state = State::IDLE;
    digitalWrite(FILL_RELAY, LOW);
    rgb_set(green);
  }
}
