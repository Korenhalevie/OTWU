#include <Arduino.h>
#include "config.h"
#include "globals.h"
#include "TaskScheduler/TaskScheduler.h"
#include "NetworkManager/NetworkManager.h"

LEDController ledController;
TaskScheduler taskScheduler;
WebServerManager webServerManager(&ledController, &taskScheduler);
CaptivePortalManager captivePortal(WIFI_SSID, LOCAL_IP, GATEWAY_IP, REDIRECT_URL);

void setup() {
    Serial.begin(9600);
    NetworkManager::setupWiFiAndServices();
}

void loop() {
    taskScheduler.handleScheduledLighting();
    NetworkManager::handleWiFiTasks();
    delay(10000);
}
