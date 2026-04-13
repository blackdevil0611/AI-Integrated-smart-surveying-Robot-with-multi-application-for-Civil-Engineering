#include <WiFi.h>
#include <esp_now.h>
#include <Servo.h>

typedef struct {
  bool arm_pick;
} Data;

Data data;

Servo base, arm, claw;

void onReceive(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&data, incomingData, sizeof(data));
}

void setup() {
  Serial.begin(115200);

  base.attach(13);
  arm.attach(12);
  claw.attach(14);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {

  if (data.arm_pick) {
    base.write(90);
    arm.write(60);
    claw.write(30); // close
    delay(1000);

    claw.write(90); // open
    delay(1000);
  }
}