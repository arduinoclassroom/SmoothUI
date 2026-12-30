// SmoothUI - WakeUpAlarm
// The wake-up time picker on a 1.47" 320x172 ST7789 TFT: turn to choose the
// hour, the minute or AM/PM, press to edit it, then switch the alarm on.
//
// Wiring (ESP32, change to your pins):
//   TFT: SCL -> 18, SDA -> 23, CS -> 5, DC -> 16, RES -> 17, BLK -> 3.3 V
//   Encoder: A -> 32, B -> 33, push -> 25

#define SMOOTHUI_ST7789_320X172
#define SMOOTHUI_PIN_SCLK 18
#define SMOOTHUI_PIN_MOSI 23
#define SMOOTHUI_PIN_CS 5
#define SMOOTHUI_PIN_DC 16
#define SMOOTHUI_PIN_RST 17
// #define SMOOTHUI_ROTATION 3   // if the picture is upside down
#include <SmoothUI.h>

SmoothUI ui;
SmoothEncoder knob(32, 33, 25);
SmoothMenu menu("Alarm clock");

int wakeAt = 6 * 60 + 55;   // minutes after midnight: 6:55 AM
bool wakeOn = false;

void onWake(int minutes, bool on) {
  // Set your alarm here. Runs when the alarm is switched on or off.
  Serial.print(on ? "Alarm on, " : "Alarm off, ");
  Serial.print(minutes / 60);
  Serial.print(minutes % 60 < 10 ? ":0" : ":");
  Serial.println(minutes % 60);
}

void setup() {
  Serial.begin(115200);
  menu.addTime("Wake-up time", &wakeAt, &wakeOn, onWake);
  knob.begin();
  ui.begin(&menu, &knob);
}

void loop() {
  ui.update();
}
