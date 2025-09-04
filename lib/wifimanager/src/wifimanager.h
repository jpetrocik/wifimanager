#ifndef WIFIMANAGER_H
#define WIFIMANAGER_H

enum WIFI_MANAGER_EVENTS
{
  STATION_STARTING,
  STATION_CONNECTED,
  STATION_AUTH_FAILED,
  STATION_DISCONNECTED,
  ACCESS_POINT_STARTING
};

typedef void(*WifiManagerEventHandler)(WIFI_MANAGER_EVENTS event);

void wifi_manager_setup(const char *ssid, const char *password, const char *ap_ssid);
void wifi_manager_loop();
void wifi_manager_startStationMode(const char* ssid, const char* password);
void wifi_manager_startAccessPointMode(const char *ssid);
void wifi_manager_setEventHandler(WifiManagerEventHandler handler);
#endif