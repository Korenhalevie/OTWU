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
    void initTime(String timezone)
    {
        struct tm timeinfo;

        Serial.println("Setting up time");
        configTime(0, 0, "pool.ntp.org"); // First connect to NTP server, with 0 TZ offset
        DPRINTLN("⏳ Waiting for time sync...");
        // delay(100); // Needed??
        if (!getLocalTime(&timeinfo))
        {
            Serial.println("  Failed to obtain time");
            return;
        }

        const char *tzstr = timezone.c_str();

        Serial.printf("Got the time from NTP. Setting Timezone to %s\n", tzstr);
        setenv("TZ", tzstr, 1); //  Adjust TZ. Clock settings are adjusted to show the new local time
        tzset();

        if (!getLocalTime(&timeinfo))
        {
            Serial.println("Failed to obtain time after setting TZ");
            return;
        }
        Serial.println(&timeinfo, "Local time: %A, %B %d %Y %H:%M:%S zone %Z %z ");

        // Maybe this is no longer needed, consider removing
        char currentTime[6];
        sprintf(currentTime, "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
        DPRINTLN(currentTime);
    }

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

            initTime("IST-2IDT,M3.4.4/26,M10.5.0"); // Israel...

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
