// บอร์ดส่ง (Sender)
#include <WiFi.h>
#include <esp_now.h>

const int BOOT_BTN = 0;
uint8_t receiverMac[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
bool ledState = false;
int lastBtn = HIGH;

void setup() {
  pinMode(BOOT_BTN, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMac, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  int btn = digitalRead(BOOT_BTN);
  if (lastBtn == HIGH && btn == LOW) {
    ledState = !ledState;
    esp_now_send(receiverMac, (uint8_t*)&ledState, sizeof(ledState));
    delay(200);
  }
  lastBtn = btn;
}
