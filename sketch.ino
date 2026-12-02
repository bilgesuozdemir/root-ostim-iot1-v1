#include <Arduino.h>
#include <stdio.h>
#include <string.h>

static const int TRIG_PIN = 5;
static const int ECHO_PIN = 18;
static const int GREEN_LED_PIN = 26;
static const int RED_LED_PIN = 27;
static const float THRESHOLD_CM = 50.0f;

static const char *last_state = "";
static unsigned long event_count = 0;

static float measure_distance_cm(void) {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return (duration * 0.0343f) / 2.0f;
}

static void update_leds(const char *state) {
  if (strcmp(state, "DOLU") == 0) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
  } else {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);
  }
}
