// WebServerManager.h
#ifndef WEBSERVERMANAGER_H
#define WEBSERVERMANAGER_H

#include <ESPAsyncWebServer.h>
#include "LEDController/LEDController.h"

class WebServerManager {
private:
    AsyncWebServer _server;
    LEDController* _ledController;

    void setupRootPage();
    void setupColorHandler();
    void setupBrightnessHandler();
    void setupScheduleHandler();
    void setupClearScheduleHandler();
    void setupForgetWiFiHandler();
    String generateHtmlPage(const String& greenWindows, const String& currentColor);

public:
    WebServerManager(LEDController* led);
    void setup();
};

#endif // WEBSERVERMANAGER_H
