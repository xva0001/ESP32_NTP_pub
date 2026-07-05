#include "wifiConn.h"

wifiConn::wifiConn(){

    Serial.printf("\nwifi started conn trial");

    

}

bool wifiConn::startConn(){

    WiFi.mode(WIFI_STA);
        WiFi.begin(this->SSID,this->PASSWORD);

    int attempts = 0;

    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        attempts++;
        Serial.printf("\nconnecting ...");
    }

    if (WiFi.status() == WL_CONNECTED)
    {   
        Serial.printf("\nConnected !");
        return true;
    }else{
        Serial.printf("Fail to conn");
        return false;
    }
}

void wifiConn::disConn(){
    WiFi.disconnect(true);

    WiFi.mode(WIFI_OFF);

    Serial.printf("\nDisconnected !");
}
wifiConn::~wifiConn(){

}