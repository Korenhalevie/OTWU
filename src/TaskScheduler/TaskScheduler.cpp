// TaskScheduler.cpp
#include "TaskScheduler.h"
#include "ScheduleManager/ScheduleManager.h"
#include "LEDController/LEDController.h"
#include <time.h>

extern LEDController ledController;

TaskScheduler::TaskScheduler() {}

bool TaskScheduler::getSchedulingMode(){
    Serial.println(String("🔒 Current Scheduling Mode: ") + String(isManualMode ? "Manual" : "Automatic"));
    return isManualMode;
}

void TaskScheduler::setSchedulingMode(bool isManual) {
    isManualMode = isManual;
}

void TaskScheduler::handleScheduledLighting() {
    static unsigned long lastCheck = 0;
    
    if (isManualMode) {
        DPRINTLN("🔒 Manual mode active: Skipping scheduled lighting check");
        return;
    }

    if (millis() - lastCheck < 1000) return;
    lastCheck = millis();

    char currentTime[6];
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    sprintf(currentTime, "%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min);
    String nowStr(currentTime);

    DPRINT("⏰ currentTime: ");
    DPRINTLN(currentTime);

    String greenWindowStr = ScheduleManager::getGreenWindows();
    DPRINTLN("⏰ greenWindowStr: " + greenWindowStr);

    String greenWindows[10]; // support up to 10 windows
    int delimiterIndex;
    int index = 0;
    int startIndex = 0;

    while ((delimiterIndex = greenWindowStr.indexOf(',', startIndex)) != -1) {
        greenWindows[index++] = greenWindowStr.substring(startIndex, delimiterIndex);
        startIndex = delimiterIndex + 1;
    }

    // Add the last part
    greenWindows[index++] = greenWindowStr.substring(startIndex);
    
    for (int i = 0; i < index; i++) {
        DPRINTLN("Checking window: " + greenWindows[i]);
        int dashIndex = greenWindows[i].indexOf('-');
        if (dashIndex != -1) {
            String startTime = greenWindows[i].substring(0, dashIndex);
            String endTime = greenWindows[i].substring(dashIndex + 1);
            DPRINT("⏰ Checking window times: " + startTime + " to " + endTime + "\n");
            if (nowStr >= startTime && nowStr <= endTime) {
                ledController.setColor("green");
                DPRINTLN("💡 Within green window: Made sure LED is set");
                return;
            }
        }
    }

    DPRINTLN("💡 Outside green windows: Setting LED to RED");
    ledController.setColor("red");
}
