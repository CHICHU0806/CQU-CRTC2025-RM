#include "decodeTask.h"
#include "PS2.h"

volatile PS2Data ps2Data;

void DecodeTask::run() {

    PS2_Init();

    PS2RawData raw{};

    for (;;) {
        if (PS2_ReadRaw(&raw)) {
            uint16_t key =
                    static_cast<uint16_t>(raw.buttonLow)
                    |
                    (
                        static_cast<uint16_t>(raw.buttonHigh)
                        << 8
                    );

            // PS2 按键低有效
            key = static_cast<uint16_t>(~key);

            ps2Data.up = (key & (1U << 4)) != 0;
            ps2Data.right = (key & (1U << 5)) != 0;
            ps2Data.down = (key & (1U << 6)) != 0;
            ps2Data.left = (key & (1U << 7)) != 0;

            ps2Data.l2 = (key & (1U << 8)) != 0;
            ps2Data.r2 = (key & (1U << 9)) != 0;
            ps2Data.l1 = (key & (1U << 10)) != 0;
            ps2Data.r1 = (key & (1U << 11)) != 0;

            ps2Data.Y = (key & (1U << 12)) != 0;
            ps2Data.B = (key & (1U << 13)) != 0;
            ps2Data.A = (key & (1U << 14)) != 0;
            ps2Data.X = (key & (1U << 15)) != 0;

            ps2Data.rx = static_cast<int16_t>(raw.rightX) - 128;
            ps2Data.ry = static_cast<int16_t>(raw.rightY) - 128;
            ps2Data.lx = static_cast<int16_t>(raw.leftX) - 128;
            ps2Data.ly = static_cast<int16_t>(raw.leftY) - 128;
        }

        osDelay(30);
    }
}


extern "C" {
    static DecodeTask decode_task;

    void DecodeTask_Init() {
        decode_task.start((char *) "DecodeTask",512,osPriorityAboveNormal);
    }
}
