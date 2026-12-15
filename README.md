1. HTTP Web Server LED Control (01-http-web-led/)
	• ESP32 connects to local Wi-Fi and runs an HTTP server on port 80; requesting /on or /off from a phone browser switches GPIO 2.
	• Demo video: https://youtube.com/shorts/gK-f5pTgpeA
2. Board-to-Board Wireless Control via ESP-NOW (02-espnow-button-led/)
	• Pressing the BOOT button (GPIO 0, active LOW) on the sender ESP32 sends a 1-byte state packet directly to the receiver's MAC address over ESP-NOW to toggle GPIO 2.
	• Demo video: https://youtube.com/shorts/7WruREXMhSw
3. Telegram Bot Remote LED Control (03-telegram-bot-led/)
	• ESP32 polls the Telegram Bot API over HTTPS every 1 second, checks chat_id, and switches GPIO 2 on on / off messages.
	• Demo video: https://youtube.com/shorts/1sQhl1O2xIM
