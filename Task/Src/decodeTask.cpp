//
// Created by 20852 on 2025/10/12.
//

#include "decodeTask.h"

volatile PS2Data ps2Data;

void DecodeTask::run() {
    uint8_t tx_buf[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    uint8_t rx_buf[9] = {};

    for (;;) {
        PS2_Read(tx_buf, rx_buf);

        uint16_t key = (uint16_t)rx_buf[3] | ((uint16_t)rx_buf[4] << 8);
        key = ~key;

        ps2Data.up       = (key & (1 << 4)) != 0;
        ps2Data.right    = (key & (1 << 5)) != 0;
        ps2Data.down     = (key & (1 << 6)) != 0;
        ps2Data.left     = (key & (1 << 7)) != 0;

        ps2Data.l2       = (key & (1 << 8)) != 0;
        ps2Data.r2       = (key & (1 << 9)) != 0;
        ps2Data.l1       = (key & (1 << 10)) != 0;
        ps2Data.r1       = (key & (1 << 11)) != 0;

        ps2Data.Y        = (key & (1 << 12)) != 0;
        ps2Data.B        = (key & (1 << 13)) != 0;
        ps2Data.A        = (key & (1 << 14)) != 0;
        ps2Data.X        = (key & (1 << 15)) != 0;

        // 摇杆值
        ps2Data.rx       = rx_buf[5]-128;
        ps2Data.ry       = rx_buf[6]-128;
        ps2Data.lx       = rx_buf[7]-128;
        ps2Data.ly       = rx_buf[8]-128;

        osDelay(125);                 //支持自定义改变读取信息周期，不过要注意硬件限制，不能太快否则会断连
    }
}

extern "C" {
    static DecodeTask decode_task;

    void DecodeTask_Init() {
        decode_task.start((char*)"DecodeTask", 512, osPriorityAboveNormal);//栈大小足够大，优先级足够高
    }

    extern volatile PS2Data ps2Data;
}