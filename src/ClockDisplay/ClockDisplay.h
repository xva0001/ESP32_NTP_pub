#ifndef CLOCK_DISPLAY_H
#define CLOCK_DISPLAY_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <time.h>
#include <WiFiUdp.h>   

class ClockDisplay {
public:
    ClockDisplay(uint8_t sda = 21, uint8_t scl = 22);
    bool begin();
    bool connectWiFi(const char* ssid, const char* password);
    
    
    bool syncTime(const char* ntpServer = "pool.ntp.org", 
                  long gmtOffsetSec = 28800, 
                  int daylightOffsetSec = 0);
    
    
    bool syncTimePrecise(const char* ntpServer = "pool.ntp.org",
                         long gmtOffsetSec = 28800);
    
    void updateDisplay();
    bool isTimeValid();

private:
    Adafruit_SSD1306 _display;
    struct tm _timeinfo;
    bool _timeOk;
    
    void _drawTime(const char* timeStr, const char* dateStr, const char* weekStr);
    
    
    
    uint32_t _ntpTimestampToUnix(uint32_t ntpTimestamp);
};

#endif