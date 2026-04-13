#include <WiFi.h>
#include <esp_now.h>

typedef struct {
  int x;
  int y;
  bool fwd, back, left, right, stop;
  bool arm_pick;
} Data;

Data data;

// Motor pins
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12

// Sensors
#define TRIG 5
#define ECHO 18
#define FIRE 19
#define MOISTURE 34

void onReceive(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(FIRE, INPUT);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH) * 0.034 / 2;
}

void loop() {

  // MOTOR CONTROL
  if (data.fwd) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (data.back) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  if (data.left) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (data.right) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  // SENSOR DATA
  long distance = getDistance();
  int fire = digitalRead(FIRE);
  int moisture = analogRead(MOISTURE);

  Serial.print("Distance: "); Serial.println(distance);
  Serial.print("Fire: "); Serial.println(fire);
  Serial.print("Moisture: "); Serial.println(moisture);

  delay(200);
}