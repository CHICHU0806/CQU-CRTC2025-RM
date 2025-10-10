//
// Created by 20852 on 2025/10/9.
//

#ifndef C8T6_BSP_H
#define C8T6_BSP_H

#pragma once
#include "main.h"

#ifdef __cplusplus
enum class MotorType {
    DC,      // 普通直流电机
    Servo    // 舵机
};

class Motor {
public:
    Motor(TIM_HandleTypeDef* tim, uint32_t channel, MotorType type);

    void bsp_init();
    void setSpeed(float duty);    // [0.0, 1.0] 控制直流电机
    void setAngle(float angle);   // [0, 180] 控制舵机

private:
    TIM_HandleTypeDef* m_tim;
    uint32_t m_channel;
    MotorType m_type;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void BSP_Init();
    void Servo_SetAngle(float angle);
    void DC_SetSpeed(float duty);

#ifdef __cplusplus
}
#endif

#endif //C8T6_BSP_H