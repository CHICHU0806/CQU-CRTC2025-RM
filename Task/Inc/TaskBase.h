#ifndef C8T6_TASKBASE_H
#define C8T6_TASKBASE_H

#pragma once

#include "cmsis_os.h"
#include "main.h"

#ifdef __cplusplus

class TaskBase
{
public:
    virtual ~TaskBase() = default;

    virtual void run() = 0;

    bool start(const char* name,uint32_t stackSize,osPriority priority){
        osThreadDef_t taskDef{};

        taskDef.name      = const_cast<char*>(name);
        taskDef.pthread   = taskEntry;
        taskDef.tpriority = priority;
        taskDef.instances = 1;
        taskDef.stacksize = stackSize;

        handle_ = osThreadCreate(&taskDef,this);

        return handle_ != nullptr;
    }

    bool isCreated() const
    {
        return handle_ != nullptr;
    }

protected:
    osThreadId handle_ = nullptr;

private:
    static void taskEntry(void const* argument)
    {
        if (argument == nullptr)
        {
            return;
        }

        auto* task =static_cast<TaskBase*>(const_cast<void*>(argument));

        task->run();
    }
};

#endif

#endif // C8T6_TASKBASE_H