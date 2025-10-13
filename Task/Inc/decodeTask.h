//
// Created by 20852 on 2025/10/12.
//

#ifndef C8T6_DECODETASK_H
#define C8T6_DECODETASK_H

#pragma once
#include "TaskBase.h"
#include "PS2.h"

struct PS2Data {
    // 方向键
    bool up, down, left, right;
    // 肩键
    bool l1, l2, r1, r2;
    // 形状键
    bool Y, B, A, X;
    // 摇杆
    int8_t lx, ly, rx, ry;
};

#ifdef __cplusplus
class DecodeTask : public TaskBase {
public:
    void run() override;   // 继承并实现 run()
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void DecodeTask_Init();

    extern volatile PS2Data ps2Data;

#ifdef __cplusplus
}
#endif

#endif //C8T6_DECODETASK_H