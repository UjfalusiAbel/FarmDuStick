#include <Arduino.h>

#define JOYSTICK1_AXIS_X_PIN 1
#define JOYSTICK1_AXIS_Y_PIN 2
#define JOYSTICK1_BUTTON1 6
#define JOYSTICK1_BUTTON2 7
#define JOYSTICK1_MICRO_JOYSTICK_AXIS_X_PIN 3
#define JOYSTICK1_MICRO_JOYSTICK_AXIS_Y_PIN 4
#define JOYSTICK1_MICRO_JOYSTICK_BUTTON_PIN 5

void SetupJoysticks()
{
  pinMode(JOYSTICK1_AXIS_X_PIN, INPUT);
  pinMode(JOYSTICK1_AXIS_Y_PIN, INPUT);

  pinMode(JOYSTICK1_MICRO_JOYSTICK_AXIS_X_PIN, INPUT);
  pinMode(JOYSTICK1_MICRO_JOYSTICK_AXIS_Y_PIN, INPUT);

  pinMode(JOYSTICK1_BUTTON1, INPUT_PULLUP);
  pinMode(JOYSTICK1_BUTTON2, INPUT_PULLUP);
  pinMode(JOYSTICK1_MICRO_JOYSTICK_BUTTON_PIN, INPUT_PULLUP);
}

void setup()
{
  Serial.begin(115200);
  SetupJoysticks();
}

void loop()
{
  int rawX = analogRead(JOYSTICK1_AXIS_X_PIN);
  int rawY = analogRead(JOYSTICK1_AXIS_Y_PIN);

  int rawMicroX = analogRead(JOYSTICK1_MICRO_JOYSTICK_AXIS_X_PIN);
  int rawMicroY = analogRead(JOYSTICK1_MICRO_JOYSTICK_AXIS_Y_PIN);

  int button1 = digitalRead(JOYSTICK1_BUTTON1) == LOW ? 1 : 0;
  int button2 = digitalRead(JOYSTICK1_BUTTON2) == LOW ? 1 : 0;
  int microButton = digitalRead(JOYSTICK1_MICRO_JOYSTICK_BUTTON_PIN) == LOW ? 1 : 0;

  uint8_t x = map(rawX, 0, 4095, 0, 255);
  uint8_t y = map(rawY, 0, 4095, 0, 255);

  uint8_t microX = map(rawMicroX, 0, 4095, 0, 255);
  uint8_t microY = map(rawMicroY, 0, 4095, 0, 255);

  Serial.print(x);
  Serial.print(",");
  Serial.print(y);
  Serial.print(",");

  Serial.print(microX);
  Serial.print(",");
  Serial.print(microY);
  Serial.print(",");

  Serial.print(button1);
  Serial.print(",");
  Serial.print(button2);
  Serial.print(",");
  Serial.println(microButton);

  delay(10);
}