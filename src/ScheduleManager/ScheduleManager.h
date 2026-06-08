// ScheduleManager.h
#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>
#include "../config.h"

class ScheduleManager {
public:
    static String getGreenWindows();
    static void saveGreenWindows(const String& windows);
    static void clearGreenWindows();
};

#endif // SCHEDULE_MANAGER_H