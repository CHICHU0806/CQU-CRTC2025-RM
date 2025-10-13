//
// Created by 20852 on 2025/10/10.
//

#ifndef C8T6_CONTROLTASK_H
#define C8T6_CONTROLTASK_H

#pragma once
#include "TaskBase.h"
#include "tim.h"

#ifdef __cplusplus
class ControlTask : public TaskBase {
public:
    void run() override;   // 继承并实现 run()
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void ControlTask_Init();

#ifdef __cplusplus
}
#endif

#endif //C8T6_CONTROLTASK_H