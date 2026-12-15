// บอร์ดรับ (Receiver)
#include <WiFi.h>
#include <esp_now.h>

const int LED_PIN = 2;

void onReceive(const esp_now_recv_info* info, const uint8_t* data, int len) {
  if (len == 1) digitalWrite(LED_PIN, data[0] ? HIGH : LOW);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
}

void loop() {}
