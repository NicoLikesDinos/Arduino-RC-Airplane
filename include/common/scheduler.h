#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <Arduino.h>

#define MAX_TASKS 10
#define NO_INTERVAL 0

class Scheduler 
{
    typedef void (*TaskFunction)();

    struct Task 
    {
        bool active;
        bool scheduled;
        bool catchUp;
        uint32_t intervalMicros;
        uint32_t nextRunMicros;
        TaskFunction function;
    };

    public:
        Scheduler(const Scheduler&) = delete;
        Scheduler& operator=(const Scheduler&) = delete;
        Scheduler(Scheduler&&) = delete;
        Scheduler& operator=(Scheduler&&) = delete;

        static Scheduler& instance();

        void tick();
        void triggerNow(int handle);
        int registerTask(TaskFunction task, bool catchUp, uint32_t intervalMicros = NO_INTERVAL);
        void deleteTask(int handle);

    private:
        Scheduler() = default;

        Task tasks[MAX_TASKS] = {};
};

#endif // SCHEDULER_H