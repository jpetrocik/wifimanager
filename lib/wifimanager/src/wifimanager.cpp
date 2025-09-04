#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "wifimanager.h"

WiFiEventHandler onStationModeGotIPEvent, onStationModeDisconnected, onStationModeConnected;

WifiManagerEventHandler wifi_manager_eventHandler;

boolean wifi_manager_connected = false;

void wifi_manager_onStationModeGotIP(const WiFiEventStationModeGotIP &evt)
{
  wifi_manager_eventHandler(STATION_CONNECTED);
}

void wifi_manager_onStationModeConnected(const WiFiEventStationModeConnected &evt)
{
  wifi_manager_connected = true;
}

void wifi_manager_onStationModeDisconnected(const WiFiEventStationModeDisconnected &evt)
{

  if (wifi_manager_connected)
  {
    if (evt.reason == WIFI_DISCONNECT_REASON_NO_AP_FOUND)
    {
      wifi_manager_eventHandler(STATION_DISCONNECTED);
      wifi_manager_connected = false;
    }
  }
}

void wifi_manager_startAccessPointMode(const char *ssid)
{
  wifi_manager_eventHandler(ACCESS_POINT_STARTING);

  WiFi.disconnect();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid);
}

void wifi_manager_startStationMode(const char *ssid, const char *password)
{
  wifi_manager_eventHandler(STATION_STARTING);

  onStationModeGotIPEvent = WiFi.onStationModeGotIP(wifi_manager_onStationModeGotIP);
  onStationModeDisconnected = WiFi.onStationModeDisconnected(wifi_manager_onStationModeDisconnected);
  onStationModeConnected = WiFi.onStationModeConnected(wifi_manager_onStationModeConnected);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
}

void wifi_manager_setup(const char *ssid, const char *password, const char *ap)
{

  if (strlen(ssid) > 0)
  {
    wifi_manager_startStationMode(ssid, password);
  }
  else
  {
    wifi_manager_startAccessPointMode(ap);
  }
}

void wifi_manager_loop()
{
}

void wifi_manager_setEventHandler(WifiManagerEventHandler handler)
{
  wifi_manager_eventHandler = handler;
}