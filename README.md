# DHT11-Library-for-STM32

DHT11 Library for STM32 using register (Bare-Metal)

## How to install lib to your project

+ Step 1: Download 2 file "dht11.c" and "dht11.h"
+ Step 2: Click right mouse to "Application/User/Core" in Keil C, then click to "Add Existing File To ..."
<img width="722" height="430" alt="image" src="https://github.com/user-attachments/assets/198226f2-cb49-4540-9d9f-2c0ea45c10ff" />

+ Step 3: Choose 2 file your download. 

## How to use
+ Step 1: Adjust STM32 series if you don't use STM32F4
In file dht11.h, you uncomment series you use
```c
//#include "stm32f1xx.h"
//#include "stm32f2xx.h"
#include "stm32f4xx.h"
```

+ Step 2: In main.c, you include library and create struct such as Example to initialize and read data
```c
// Create handle to save pin wire to Data pin
DHT11_Handle_t dht11;
// Create struct data to read data from DHT11
DHT11_Data_t data;
```

+ Step 3: Initialize your DHT11, example I wire Data pin to PE0
```c
DHT11_Init(&dht11, GPIOE, 0);
```

+ Step 4: Read data from DHT11
```c
DHT11_Read(&dht11, &data);
```
