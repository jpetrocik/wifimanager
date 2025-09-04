#include <Arduino.h>
#include <Ticker.h>

#include "wifimanager.h"

Ticker ticker;

void tick()
{
    int state = digitalRead(2);
    digitalWrite(2, !state);
}

void wifiEventHandler(WIFI_MANAGER_EVENTS event)
{
    switch (event)
    {
    case STATION_STARTING:
        Serial.println("Connecting");
        ticker.attach(.5, tick);
        break;
    case STATION_CONNECTED:
        Serial.println("Connected");
        ticker.detach();
        digitalWrite(2, HIGH);        
        break;
    case STATION_DISCONNECTED:
        Serial.println("Disconnected");
        ticker.attach(.5, tick);
        break;
    case ACCESS_POINT_STARTING:
        Serial.println("Starting AP");
        ticker.attach(.25, tick);
        break;
    }
}

void setup()
{
    Serial.begin(74880);

    pinMode(2, OUTPUT);
    digitalWrite(2, LOW);

    wifi_manager_setEventHandler(wifiEventHandler);
    wifi_manager_setup("Pnetmobile", "5623942962", "test-ap");
}

void loop()
{
    wifi_manager_loop();
}