// ScheduleManager.cpp
#include "ScheduleManager.h"
#include <Preferences.h>

String ScheduleManager::getGreenWindows() {
    Preferences pref;
    pref.begin("schedule", true);
    String windows = pref.getString("greenWindows", "");
    pref.end();
    Serial.println("📅 Retrieved green windows schedule: " + windows);
    return windows;
}

void ScheduleManager::saveGreenWindows(const String& windows) {
    Serial.println("💾 Saving green windows schedule: " + windows);
    Preferences pref;
    pref.begin("schedule", false);
    pref.putString("greenWindows", windows);
    pref.end();
}

void ScheduleManager::clearGreenWindows() {
    Serial.println("🗑️ Clearing green windows schedule");
    Preferences pref;
    pref.begin("schedule", false);
    pref.putString("greenWindows", "");
    pref.end();
}
