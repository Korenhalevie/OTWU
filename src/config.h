// Config.h
#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <IPAddress.h>

// WiFi Configuration
#define WIFI_SSID "OTWU"

// Static IP Configuration
const IPAddress LOCAL_IP(4, 3, 2, 1);
const IPAddress GATEWAY_IP(4, 3, 2, 1);
const IPAddress SUBNET_MASK(255, 255, 255, 0);
const IPAddress DNS(8, 8, 8, 8);

// Redirect URL for Captive Portal
const String REDIRECT_URL = "http://192.168.1.200";

#ifdef DEBUG
    constexpr bool DEBUG_MODE = true;
    #define DPRINT(...) Serial.print(__VA_ARGS__)
    #define DPRINTLN(...) Serial.println(__VA_ARGS__)
    #define DPRINTF(...) Serial.printf(__VA_ARGS__)
    constexpr uint16_t MAIN_LOOP_DELAY = 10000;
#else
    constexpr bool DEBUG_MODE = false;
    #define DPRINT(...) (void)0
    #define DPRINTLN(...) (void)0
    #define DPRINTF(...) (void)0
    constexpr uint16_t MAIN_LOOP_DELAY = 100;
#endif

#endif // CONFIG_H
