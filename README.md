# STM32F3_Inclinometer

**Опис роботи приладу**
Цей проєкт реалізує інклінометр на базі плати STM32F3Discovery із використанням акселерометра LSM303. Пристрій визначає кути нахилу плати (roll і pitch) і відображає напрямок нахилу за допомогою LED-індикації на платі.

**Формули визначення кутів орієнтації**
<img width="322" height="137" alt="image" src="https://github.com/user-attachments/assets/6cba0e65-47e1-4dc2-8f7f-df253de64d8b" />

**Основні нюанси коду апаратної частини**
Ініціалізація акселерометра LSM303:
/* CTRL_REG1_A: 75 Hz, XYZ enable */
data = 0x57;
HAL_I2C_Mem_Write(&hi2c1, LSM303_ACC_ADDR, 0x20, 1, &data, 1, HAL_MAX_DELAY);
/* CTRL_REG4_A: ±2g */
data = 0x00;
HAL_I2C_Mem_Write(&hi2c1, LSM303_ACC_ADDR, 0x23, 1, &data, 1, HAL_MAX_DELAY);
Використовуються регістри CTRL_REG1_A та CTRL_REG4_A для налаштування частоти та діапазону.
Дані акселерометра зчитуються через I2C з адреси 0x28 (LSB/MSB).

**Спосіб відображення**
Використовуються LED на платі STM32F3Discovery.
Кожен кут нахилу відповідає певній комбінації LED (верх, низ, ліво, право, комбінації по діагоналі).
Поріг відображення: 10° (ANGLE_THRESHOLD).

**Результат роботи**
![photo_2025-12-14_17-35-23](https://github.com/user-attachments/assets/c7a4de96-0272-45cf-b8fe-8f5393d25a51)
![photo_2025-12-14_17-35-21](https://github.com/user-attachments/assets/3dffc02f-9cfd-4ab8-8f4d-86d92593f7ce)
