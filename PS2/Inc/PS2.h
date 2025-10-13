//
// Created by 20852 on 2025/10/12.
//

#ifndef C8T6_PS2_H
#define C8T6_PS2_H

#pragma once
#include "main.h"
#include "spi.h"

#ifdef __cplusplus
class PS2 {
public:
    PS2(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin);

    // 读取
    void read(uint8_t* tx_buf, uint8_t* rx_buf);

    // 接收
    uint8_t get(uint8_t data);

private:
    SPI_HandleTypeDef* m_hspi;
    GPIO_TypeDef* m_csPort;
    uint16_t m_csPin;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

    void PS2_Read(uint8_t* tx_buf, uint8_t* rx_buf);
    void PS2_Get(uint8_t data);

#ifdef __cplusplus
}
#endif


#endif //C8T6_PS2_H