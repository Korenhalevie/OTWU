// WebServerManager.h
#ifndef WEBSERVERMANAGER_H
#define WEBSERVERMANAGER_H

#include <ESPAsyncWebServer.h>
#include "LEDController/LEDController.h"
#include "TaskScheduler/TaskScheduler.h"
#include "../config.h"

class WebServerManager {
private:
    AsyncWebServer _server;
    LEDController* _ledController;
    TaskScheduler* _taskScheduler;

    void setupRootPage();
    void setupColorHandler();
    void setupBrightnessHandler();
    void setupScheduleHandler();
    void setupClearScheduleHandler();
    void setupForgetWiFiHandler();
    void toggleManualMode();
    String generateHtmlPage(const String& greenWindows, const String& currentColor, const bool IsManual);

public:
    WebServerManager(LEDController* led, TaskScheduler* taskScheduler);
    void setup();
};

#endif // WEBSERVERMANAGER_H
