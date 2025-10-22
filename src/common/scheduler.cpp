#include "common/scheduler.h"

Scheduler& Scheduler::instance() 
{
    static Scheduler inst;
    return inst;
}

void Scheduler::tick() 
{
    uint32_t nextDueMicros = UINT32_MAX;
    for (int i = 0; i < MAX_TASKS; ++i) 
    {
        uint32_t currentMicros = micros();
        while (tasks[i].active && tasks[i].scheduled && currentMicros >= tasks[i].nextRunMicros) 
        {
            if (tasks[i].intervalMicros == NO_INTERVAL) 
            {
                tasks[i].scheduled = false;
            }
            else
            {
                if (tasks[i].catchUp)
                {
                    tasks[i].nextRunMicros += tasks[i].intervalMicros;
                }
                else 
                {
                    tasks[i].nextRunMicros = currentMicros + tasks[i].intervalMicros;
                }
            }
            tasks[i].function();
            currentMicros = micros();
        }
        
        if ((int32_t)(tasks[i].nextRunMicros - nextDueMicros) < 0) 
        {
            nextDueMicros = tasks[i].nextRunMicros;
        }
    }

    // TODO: Use cpu_sleep and wake up at nextDueMicros
}

void Scheduler::triggerNow(int handle) 
{
    if (handle < 0 || handle >= MAX_TASKS) 
    {
        return;
    }
    if (tasks[handle].active) 
    {
        tasks[handle].scheduled = true;
        tasks[handle].nextRunMicros = micros();
    }
}

int Scheduler::registerTask(TaskFunction task, bool catchUp, uint32_t intervalMicros) 
{
    for (int i = 0; i < MAX_TASKS; ++i) 
    {
        if (tasks[i].active == false) 
        {
            tasks[i].active = true;
            tasks[i].scheduled = intervalMicros != NO_INTERVAL;
            tasks[i].catchUp = catchUp;
            tasks[i].intervalMicros = intervalMicros;
            tasks[i].nextRunMicros = micros() + intervalMicros;
            tasks[i].function = task;
            return i;
        }
    }
    return -1;
}

void Scheduler::deleteTask(int handle) 
{
    if (handle < 0 || handle >= MAX_TASKS) 
    {
        return;
    }

    tasks[handle] = {};
}