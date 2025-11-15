// NetworkManager.cpp
#include "NetworkManager.h"
#include <WiFi.h>
#include <ESPmDNS.h>
#include <time.h>
#include "./Config.h"
#include "CaptivePortalManager/CaptivePortalManager.h"
#include "LEDController/LEDController.h"
#include "WebServerManager/WebServerManager.h"
#include "Globals.h"

extern LEDController ledController;
extern WebServerManager webServerManager;
extern CaptivePortalManager captivePortal;

namespace NetworkManager
{

    void setupWiFiAndServices()
    {
        bool connected = captivePortal.connectToWiFi();

        if (!connected)
        {
            DPRINTLN("⚠️ Not connected to WiFi. Running in Access Point mode.");
            return;
        }

        DPRINTLN("✅ Connected to WiFi!");

        unsigned long startTime = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - startTime < 10000)
        {
            delay(500);
            DPRINT(".");
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            DPRINTLN("\n🚀 Starting Web Server...");

            if (MDNS.begin("otw"))
            {
                DPRINTLN("🌍 mDNS responder started at http://otw.local");
            }
            else
            {
                DPRINTLN("❌ Failed to start mDNS");
            }

            configTime(2 * 3600, 0, "pool.ntp.org", "time.nist.gov");
            DPRINTLN("⏳ Waiting for time sync...");
            unsigned long start = millis();
            while (time(nullptr) < 100000 && millis() - start < 10000)
            {
                delay(500);
                DPRINT(".");
            }
            
            DPRINT("\n⏰ Time synced! Current time: ");
            time_t now = time(nullptr);
            struct tm *timeinfo = localtime(&now);
            char currentTime[6];
            sprintf(currentTime, "%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min);
            DPRINTLN(currentTime);

            ledController.setup();
            webServerManager.setup();
        }
        else
        {
            DPRINTLN("\n⚠️ No internet connection, skipping MQTT setup.");
        }
    }

    void handleWiFiTasks()
    {
        if (WiFi.status() != WL_CONNECTED)
        {
            captivePortal.processDNSRequests();
        }
    }

} // namespace NetworkManager
