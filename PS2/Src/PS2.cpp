//
// Created by 20852 on 2025/10/12.
//

#include "../Inc/PS2.h"

PS2::PS2(SPI_HandleTypeDef* hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin)
    : m_hspi(hspi), m_csPort(cs_port), m_csPin(cs_pin) {}

uint8_t PS2::get(uint8_t data) {
    uint8_t rx = 0;
    HAL_SPI_TransmitReceive(m_hspi, &data, &rx, 1, 10);
    return rx;
}

void PS2::read(uint8_t* tx_buf, uint8_t* rx_buf) {
    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_RESET);
    HAL_Delay(1);

    for (int i = 0; i < 9; i++) {
        rx_buf[i] = get(tx_buf[i]);
        HAL_Delay(1);
    }

    HAL_GPIO_WritePin(m_csPort, m_csPin, GPIO_PIN_SET);
    HAL_Delay(10);
}

extern "C"{
    static  PS2 ps2(&hspi1, GPIOA, GPIO_PIN_4);

    void PS2_Read(uint8_t* tx_buf, uint8_t* rx_buf) {
        ps2.read(tx_buf, rx_buf);
    }

    void PS2_Get(uint8_t data) {
        ps2.get(data);
    }

}