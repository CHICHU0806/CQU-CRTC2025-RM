//
// Created by 20852 on 2025/10/10.
//

    #include "controlTask.h"
#include "bsp.h"

void ControlTask::run() {
    BSP_Init();

    for (;;) {
        DC_SetSpeed(0.5);
        osDelay(10);
    }
}

extern "C" {

    static ControlTask control_task;

    void ControlTask_Init() {
        control_task.start((char*)"ControlTask", 256, osPriorityNormal);
    }
}
