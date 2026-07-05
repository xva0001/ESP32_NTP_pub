#include <Arduino.h>
#include "ClockDisplay/ClockDisplay.h"
#include "wifiConn/wifiConn.h"
ClockDisplay clockDisplay;
unsigned long lastSyncTime = 0;
const unsigned long RESYNC_INTERVAL_MS = 3600000; // 1 hour
wifiConn wificonn;
const char* pool_addr = "pool.ntp.org";
void performSync()
{
    Serial.println("Re-syncing time...");
    wificonn.startConn();
    if (clockDisplay.syncTimePrecise(pool_addr, 28800))
    {
        Serial.println("Re-sync OK");
        lastSyncTime = millis();
    }
    else
    {
        Serial.println("Re-sync failed");
    }
    wificonn.disConn();
}

void setup()
{
    Serial.begin(115200);
    if (!clockDisplay.begin())
    {
        Serial.println("OLED init failed");
        while (1)
            ;
    }

    
    if (!wificonn.startConn())
    {
        Serial.println("WiFi failed");
    }
    else
    {
        if (clockDisplay.syncTimePrecise(pool_addr, 28800))
        {
            Serial.println("Initial sync OK");
            lastSyncTime = millis();
        }
        else
        {
            clockDisplay.syncTime(); 
            lastSyncTime = millis();
        }
    }
    wificonn.disConn();
}
void loop()
{
    
    struct timeval tv;
    gettimeofday(&tv, NULL);

    
    static time_t last_sec = 0;

    
    if (tv.tv_sec != last_sec)
    {
        clockDisplay.updateDisplay(); 
        last_sec = tv.tv_sec;

        struct tm tm_now;
        localtime_r(&tv.tv_sec, &tm_now);
        Serial.printf("System sec: %d, usec: %ld\n", tm_now.tm_sec, tv.tv_usec);
    }


    unsigned long now = millis();
    if (lastSyncTime != 0 && (now - lastSyncTime >= RESYNC_INTERVAL_MS || now < lastSyncTime))
    {
        performSync();
    }

    long us_to_next_sec = 1000000 - tv.tv_usec;

    if (us_to_next_sec > 5000) 
    {
        delay((us_to_next_sec - 2000) / 1000); 
    }
    else 
    {
        yield();
    }
}