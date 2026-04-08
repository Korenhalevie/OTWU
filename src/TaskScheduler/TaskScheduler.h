// TaskScheduler.h
#include "../config.h"

#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

class TaskScheduler {
private:
    bool isManualMode = false;

public:
    TaskScheduler();
    void setSchedulingMode(bool isManual);
    bool getSchedulingMode();
    void handleScheduledLighting();
};

#endif // TASK_SCHEDULER_H
