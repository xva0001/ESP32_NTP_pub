#include "ClockDisplay.h"

// NTP Packet (RFC 5905)
typedef struct {
    uint8_t li_vn_mode;      // Leap Indicator, Version, Mode
    uint8_t stratum;         // Stratum level
    uint8_t poll;            // Poll interval
    uint8_t precision;       // Precision
    uint32_t rootDelay;      // Root delay
    uint32_t rootDispersion; // Root dispersion
    uint32_t refId;          // Reference ID
    uint32_t refTm_s;        // Reference timestamp seconds
    uint32_t refTm_f;        // Reference timestamp fraction
    uint32_t origTm_s;       // Origin timestamp seconds
    uint32_t origTm_f;       // Origin timestamp fraction
    uint32_t rxTm_s;         // Receive timestamp seconds
    uint32_t rxTm_f;         // Receive timestamp fraction
    uint32_t txTm_s;         // Transmit timestamp seconds
    uint32_t txTm_f;         // Transmit timestamp fraction
} ntp_packet;

ClockDisplay::ClockDisplay(uint8_t sda, uint8_t scl)
    : _display(128, 64, &Wire, -1), _timeOk(false) {
    Wire.begin(sda, scl);
}

bool ClockDisplay::begin() {
    if(!_display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) return false;
    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);
    _display.display();
    return true;
}

bool ClockDisplay::connectWiFi(const char* ssid, const char* password) {
    WiFi.begin(ssid, password);
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        attempts++;
    }
    return WiFi.status() == WL_CONNECTED;
}


bool ClockDisplay::syncTime(const char* ntpServer, long gmtOffsetSec, int daylightOffsetSec) {
    configTime(gmtOffsetSec, daylightOffsetSec, ntpServer);
    int retry = 0;
    _timeOk = false;
    while (!_timeOk && retry < 5) {
        delay(1000);
        _timeOk = getLocalTime(&_timeinfo);
        retry++;
    }
    return _timeOk;
}

uint32_t ClockDisplay::_ntpTimestampToUnix(uint32_t ntpTimestamp) {

    return ntpTimestamp - 2208988800UL;
}

bool ClockDisplay::syncTimePrecise(const char* ntpServer, long gmtOffsetSec) {
    WiFiUDP udp;
    if(!udp.begin(123)) return false;
    
    ntp_packet packet;
    memset(&packet, 0, sizeof(packet));
    packet.li_vn_mode = 0b11100011; // VN=4, Mode=3
    
    
    struct timeval t1;
    gettimeofday(&t1, NULL); 
    
    udp.beginPacket(ntpServer, 123);
    udp.write((uint8_t*)&packet, sizeof(packet));
    if(!udp.endPacket()) return false;
    
    
    uint32_t startMs = millis();
    while (udp.parsePacket() == 0) {
        if (millis() - startMs > 2000) return false;
        yield();
    }
    
    
    struct timeval t4;
    gettimeofday(&t4, NULL);
    
    ntp_packet reply;
    udp.read((uint8_t*)&reply, sizeof(reply));
    
    
    uint32_t t2_s = ntohl(reply.rxTm_s) - 2208988800UL;
    uint32_t t3_s = ntohl(reply.txTm_s) - 2208988800UL;
    
    uint32_t t2_us = (uint64_t)ntohl(reply.rxTm_f) * 1000000 >> 32;
    uint32_t t3_us = (uint64_t)ntohl(reply.txTm_f) * 1000000 >> 32;

    long rtt_us = (t4.tv_sec - t1.tv_sec) * 1000000 + (t4.tv_usec - t1.tv_usec);
    
    struct timeval target;
    target.tv_sec = t3_s;
    target.tv_usec = t3_us + (rtt_us / 2); // 補償網路延遲
    
    
    if (target.tv_usec >= 1000000) {
        target.tv_sec++;
        target.tv_usec -= 1000000;
    }

    
    settimeofday(&target, NULL);

    
    char tz_buf[20];
    sprintf(tz_buf, "GMT%ld", -gmtOffsetSec / 3600); 
    setenv("TZ", tz_buf, 1);
    tzset();

    udp.stop();
    _timeOk = true;
    return true;
}

void ClockDisplay::updateDisplay() {
    if(!_timeOk) {
        _display.clearDisplay();
        _display.setCursor(0, 20);
        _display.setTextSize(1);
        _display.println("Time not synced");
        _display.display();
        return;
    }
    if(!getLocalTime(&_timeinfo)) {
        _timeOk = false;
        return;
    }
    char timeStr[9];
    char dateStr[11];
    char weekStr[10];
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &_timeinfo);
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", &_timeinfo);
    strftime(weekStr, sizeof(weekStr), "%a", &_timeinfo);
    _drawTime(timeStr, dateStr, weekStr);
}

void ClockDisplay::_drawTime(const char* timeStr, const char* dateStr, const char* weekStr) {
    _display.clearDisplay();
    _display.setTextSize(2);
    _display.setCursor(0, 10);
    _display.print(timeStr);
    _display.setTextSize(1);
    _display.setCursor(0, 45);
    _display.print(dateStr);
    _display.setCursor(70, 55);
    _display.print(weekStr);
    _display.display();
}

bool ClockDisplay::isTimeValid() {
    return _timeOk;
}