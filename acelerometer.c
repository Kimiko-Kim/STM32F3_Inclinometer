#include "main.h"
#include <math.h>

extern I2C_HandleTypeDef hi2c1;

#define LSM303_ACC_ADDR (0x19 << 1)		// I2C address акселерометра
#define ANGLE_THRESHOLD 10.0f			// LED пороги

int16_t ax_raw, ay_raw, az_raw;
float ax, ay, az;
float roll, pitch;

void LSM303_Init(void)
{
    uint8_t data;

    /* CTRL_REG1_A: 75 Hz, XYZ enable */
    data = 0x57;
    HAL_I2C_Mem_Write(&hi2c1, LSM303_ACC_ADDR,
                      0x20, 1, &data, 1, HAL_MAX_DELAY);

    /* CTRL_REG4_A: ±2g */
    data = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, LSM303_ACC_ADDR,
                      0x23, 1, &data, 1, HAL_MAX_DELAY);
}

void LSM303_ReadAcc(int16_t *ax, int16_t *ay, int16_t *az)
{
    uint8_t buf[6];

    HAL_I2C_Mem_Read(&hi2c1, LSM303_ACC_ADDR,
                     0x28 | 0x80, 1,
                     buf, 6, HAL_MAX_DELAY);

    *ax = (int16_t)(buf[1] << 8 | buf[0]);
    *ay = (int16_t)(buf[3] << 8 | buf[2]);
    *az = (int16_t)(buf[5] << 8 | buf[4]);
}

void loop(void)
{
    LSM303_ReadAcc(&ax_raw, &ay_raw, &az_raw);

    ax = ax_raw * 0.001f;
    ay = ay_raw * 0.001f;
    az = az_raw * 0.001f;

    roll  = -atan2f(ay, az) * 57.3f;
    pitch = atan2f(ax, sqrtf(ay*ay + az*az)) * 57.3f;

    /* Гасимо всі LED */
    HAL_GPIO_WritePin(GPIOE,
        LD3_Pin | LD4_Pin | LD5_Pin | LD6_Pin |
        LD7_Pin | LD8_Pin | LD9_Pin | LD10_Pin,
        GPIO_PIN_RESET);

    /* Верх */
    if (pitch > ANGLE_THRESHOLD)
    {
        if (roll > ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD5_Pin, GPIO_PIN_SET);      // право-верх
        else if (roll < -ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD4_Pin, GPIO_PIN_SET);     // ліво-верх
        else
            HAL_GPIO_WritePin(GPIOE, LD3_Pin, GPIO_PIN_SET);     // верх
    }
    /* Низ */
    else if (pitch < -ANGLE_THRESHOLD)
    {
        if (roll > ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD9_Pin, GPIO_PIN_SET);     // право-низ
        else if (roll < -ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD8_Pin, GPIO_PIN_SET);     // ліво-низ
        else
            HAL_GPIO_WritePin(GPIOE, LD10_Pin, GPIO_PIN_SET);    // низ
    }
    /* Горизонтально */
    else
    {
        if (roll > ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD7_Pin, GPIO_PIN_SET);     // право
        else if (roll < -ANGLE_THRESHOLD)
            HAL_GPIO_WritePin(GPIOE, LD6_Pin, GPIO_PIN_SET);     // ліво
        /* інакше — плата майже рівна, всі LED вимкнені */
    }

    HAL_Delay(13); // 75 Гц
}


