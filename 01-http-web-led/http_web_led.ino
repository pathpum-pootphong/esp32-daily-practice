#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASS";
const int LED_PIN = 2;

WebServer server(80);

void sendPage() {
  String html = "<h2>ESP32 LED Control</h2>"
                "<p><a href='/on'><button>ON</button></a> "
                "<a href='/off'><button>OFF</button></a></p>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.println(WiFi.localIP());

  server.on("/", sendPage);
  server.on("/on", []() { digitalWrite(LED_PIN, HIGH); sendPage(); });
  server.on("/off", []() { digitalWrite(LED_PIN, LOW); sendPage(); });
  server.begin();
}

void loop() {
  server.handleClient();
}
