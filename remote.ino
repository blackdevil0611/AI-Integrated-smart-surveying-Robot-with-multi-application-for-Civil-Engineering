#include <WiFi.h>
#include <esp_now.h>

typedef struct {
  int x;
  int y;
  bool fwd, back, left, right, stop;
  bool arm_pick;
} Data;

Data data;

uint8_t receiverMAC[] = {0x24, 0x6F, 0x28, 0xAA, 0xBB, 0xCC}; // CHANGE

#define VRX 34
#define VRY 35
#define BTN_F 15
#define BTN_B 4
#define BTN_L 13
#define BTN_R 12
#define BTN_S 14
#define BTN_ARM 27

void setup() {
  Serial.begin(115200);

  pinMode(BTN_F, INPUT_PULLUP);
  pinMode(BTN_B, INPUT_PULLUP);
  pinMode(BTN_L, INPUT_PULLUP);
  pinMode(BTN_R, INPUT_PULLUP);
  pinMode(BTN_S, INPUT_PULLUP);
  pinMode(BTN_ARM, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer;
  memcpy(peer.peer_addr, receiverMAC, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  data.x = analogRead(VRX);
  data.y = analogRead(VRY);

  data.fwd = !digitalRead(BTN_F);
  data.back = !digitalRead(BTN_B);
  data.left = !digitalRead(BTN_L);
  data.right = !digitalRead(BTN_R);
  data.stop = !digitalRead(BTN_S);
  data.arm_pick = !digitalRead(BTN_ARM);

  esp_now_send(receiverMAC, (uint8_t*)&data, sizeof(data));
  delay(100);
}