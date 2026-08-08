#ifndef C8T6_DECODETASK_H
#define C8T6_DECODETASK_H

#include "TaskBase.h"
#include "PS2.h"

#include <stdint.h>

typedef struct
{
    uint8_t up;
    uint8_t right;
    uint8_t down;
    uint8_t left;

    uint8_t l2;
    uint8_t r2;
    uint8_t l1;
    uint8_t r1;

    uint8_t Y;
    uint8_t B;
    uint8_t A;
    uint8_t X;

    int16_t rx;
    int16_t ry;

    int16_t lx;
    int16_t ly;

    uint8_t mode;

    uint8_t online;

} PS2Data;


#ifdef __cplusplus

class DecodeTask : public TaskBase
{
public:
    void run() override;

private:
    static void decode(
        const PS2RawData& raw,
        PS2Data& output
    );

    static void clear(
        PS2Data& output
    );
};

#endif


#ifdef __cplusplus
extern "C" {
#endif

    void DecodeTask_Init(void);

    void PS2Data_Get(PS2Data* data);

#ifdef __cplusplus
}
#endif


#endif // C8T6_DECODETASK_H