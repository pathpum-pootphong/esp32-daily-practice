#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASS";
const char* BOT_TOKEN = "YOUR_BOT_TOKEN";
const char* CHAT_ID   = "YOUR_CHAT_ID";
const int LED_PIN = 2;

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);
unsigned long lastCheck = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
}

void loop() {
  if (millis() - lastCheck > 1000) {
    int n = bot.getUpdates(bot.last_message_received + 1);
    for (int i = 0; i < n; i++) {
      if (bot.messages[i].chat_id != CHAT_ID) continue;
      String text = bot.messages[i].text;
      text.toLowerCase();
      if (text == "on")  digitalWrite(LED_PIN, HIGH);
      if (text == "off") digitalWrite(LED_PIN, LOW);
    }
    lastCheck = millis();
  }
}
