#include <Arduino.h>
#include "config.h"
#include "globals.h"
#include "TaskScheduler/TaskScheduler.h"
#include "NetworkManager/NetworkManager.h"

LEDController ledController;
WebServerManager webServerManager(&ledController);
CaptivePortalManager captivePortal(WIFI_SSID, LOCAL_IP, GATEWAY_IP, REDIRECT_URL);

void setup() {
    Serial.begin(9600);
    NetworkManager::setupWiFiAndServices();
}

void loop() {
    handleScheduledLighting();
    NetworkManager::handleWiFiTasks();
    delay(10000);
}
