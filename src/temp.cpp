// // #include <Arduino.h>

// // // put function declarations here:
// // int myFunction(int, int);

// // void setup() {
// //   // put your setup code here, to run once:
// //   int result = myFunction(2, 3);
// // }

// // void loop() {
// //   // put your main code here, to run repeatedly:
// // }

// // // put function definitions here:
// // int myFunction(int x, int y) {
// //   return x + y;
// // }
// #include <Arduino.h>

// // 大多數 ESP32 開發板的內建 LED 在 Pin 2
// #define LED_PIN 2

// void setup() {
//   pinMode(LED_PIN, OUTPUT);
//   Serial.begin(115200);
// }

// void loop() {
//   digitalWrite(LED_PIN, HIGH);
//   Serial.println("LED ON");
//   delay(1000);
//   digitalWrite(LED_PIN, LOW);
//   Serial.println("LED OFF");
//   delay(1000);
// }
// // #include <Arduino.h>
// // #include "WiFi.h"

// // void setup() {
// //     Serial.begin(115200);
// //     // 設定 Wi-Fi 為站點模式並中斷目前的連線
// //     WiFi.mode(WIFI_STA);
// //     WiFi.disconnect();
// //     delay(100);
// //     Serial.println("開始掃描 Wi-Fi...");
// // }

// // void loop() {
// //     int n = WiFi.scanNetworks();
// //     Serial.println("掃描完成");
// //     if (n == 0) {
// //         Serial.println("找不到任何網路");
// //     } else {
// //         Serial.print(n);
// //         Serial.println(" 個網路被發現：");
// //         for (int i = 0; i < n; ++i) {
// //             // 列印 SSID 和 訊號強度 (RSSI)
// //             Serial.print(i + 1);
// //             Serial.print(": ");
// //             Serial.print(WiFi.SSID(i));
// //             Serial.print(" (");
// //             Serial.print(WiFi.RSSI(i));
// //             Serial.println(")");
// //             delay(10);
// //         }
// //     }
// //     Serial.println("");
// //     // 每 10 秒掃描一次
// //     delay(10000);
// // }