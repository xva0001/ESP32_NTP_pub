#include <WiFi.h>

class wifiConn
{
private:
    const char *SSID = "SSID";
    const char *PASSWORD = "123456789";
public:
    wifiConn( );
    bool startConn();
    void disConn();
    ~wifiConn();
};