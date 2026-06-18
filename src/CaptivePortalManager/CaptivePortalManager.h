#ifndef CAPTIVE_PORTAL_MANAGER_H
#define CAPTIVE_PORTAL_MANAGER_H

#include <ESPAsyncWebServer.h>
#include <DNSServer.h>
#include <WiFi.h>
#include <Preferences.h>
#include "../config.h"

class CaptivePortalManager
{
private:
    DNSServer dnsServer;
    AsyncWebServer server;
    Preferences preferences;
    const char *ssid;
    IPAddress localIP;
    IPAddress gatewayIP;
    IPAddress subnetMask;
    String redirectURL;
    bool connectedMode;
    bool inFallbackMode;
    unsigned long lastReconnectAttempt;
    static constexpr unsigned long RECONNECT_INTERVAL = 30000; // Try reconnect every 30 seconds

    void saveWiFiCredentials(const String &ssid, const String &password);
    bool loadWiFiCredentials(String &ssid, String &password);
    String generateWiFiSetupPage(int numNetworks);
    void setupMDNSAndServices();

public:
    CaptivePortalManager(const char *ssid, const IPAddress &localIP, const IPAddress &gatewayIP, const String &redirectURL);
    bool connectToWiFi(); 
    void start();  
    void processDNSRequests();
    bool isInFallbackMode() const { return inFallbackMode; }
    void attemptReconnect();
};

#endif // CAPTIVE_PORTAL_MANAGER_H
