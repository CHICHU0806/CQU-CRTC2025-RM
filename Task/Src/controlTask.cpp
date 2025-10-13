//
// Created by 20852 on 2025/10/10.
//

#include "controlTask.h"
#include "bsp.h"
#include "decodeTask.h"

void ControlTask::run() {
    BSP_Init();

    for (;;) {
        auto a = static_cast<int16_t>(ps2Data.lx);  // -128 ~ 127

        float b =(a /128.0f)*90.0f;  // -1.0 ~ 1.0

        Servo_SetAngle(-b);

        osDelay(20);
    }
}

extern "C" {

    static ControlTask control_task;

    void ControlTask_Init() {
        control_task.start((char*)"ControlTask", 512, osPriorityNormal);
    }
}
