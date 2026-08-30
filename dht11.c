#include "DHT11.h"

static void DHT11_Pin_Output(DHT11_Handle_t *dht11);
static void DHT11_Pin_Input(DHT11_Handle_t *dht11);

static void DHT11_Pin_Low(DHT11_Handle_t *dht11);
static void DHT11_Pin_High(DHT11_Handle_t *dht11);

static uint8_t DHT11_Read_Pin(DHT11_Handle_t *dht11);

static void DHT11_Delay_us(uint32_t us);

static uint8_t DHT11_Wait_Pin_State(DHT11_Handle_t *dht11,
                                    uint8_t state,
                                    uint32_t timeout);

static uint8_t DHT11_Read_Bit(DHT11_Handle_t *dht11);

static void DHT11_Enable_GPIO_Clock(GPIO_TypeDef *GPIOx)
{
    if (GPIOx == GPIOA)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    }
    else if (GPIOx == GPIOB)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    }
    else if (GPIOx == GPIOC)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    }
    else if (GPIOx == GPIOD)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    }
    else if (GPIOx == GPIOE)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
    }
    else if (GPIOx == GPIOF)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOFEN;
    }
    else if (GPIOx == GPIOG)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    }
    else if (GPIOx == GPIOH)
    {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
    }
}

void DHT11_Init(DHT11_Handle_t *dht11,
                GPIO_TypeDef *GPIOx,
                uint8_t Pin)
{
    if (dht11 == 0)
    {
        return;
    }

    dht11->GPIOx = GPIOx;
    dht11->Pin = Pin;

    DHT11_Enable_GPIO_Clock(GPIOx);

    DHT11_Pin_Output(dht11);
    DHT11_Pin_High(dht11);
}

static void DHT11_Pin_Output(DHT11_Handle_t *dht11)
{
    uint8_t pin = dht11->Pin;

    dht11->GPIOx->MODER &= ~(3U << (pin * 2));
    dht11->GPIOx->MODER |=  (1U << (pin * 2));

    /* Open-drain output */
    dht11->GPIOx->OTYPER |= (1U << pin);

    /* No internal pull-up/pull-down */
    dht11->GPIOx->PUPDR &= ~(3U << (pin * 2));

    /* High speed */
    dht11->GPIOx->OSPEEDR &= ~(3U << (pin * 2));
    dht11->GPIOx->OSPEEDR |=  (2U << (pin * 2));
}

static void DHT11_Pin_Input(DHT11_Handle_t *dht11)
{
    uint8_t pin = dht11->Pin;

    dht11->GPIOx->MODER &= ~(3U << (pin * 2));

    /* Enable internal pull-up */
    dht11->GPIOx->PUPDR &= ~(3U << (pin * 2));
    dht11->GPIOx->PUPDR |=  (1U << (pin * 2));
}

static void DHT11_Pin_Low(DHT11_Handle_t *dht11)
{
    dht11->GPIOx->BSRR = (uint32_t)1U << (dht11->Pin + 16U);
}

static void DHT11_Pin_High(DHT11_Handle_t *dht11)
{
    dht11->GPIOx->BSRR = (uint32_t)1U << dht11->Pin;
}

static uint8_t DHT11_Read_Pin(DHT11_Handle_t *dht11)
{
    return (dht11->GPIOx->IDR & ((uint32_t)1U << dht11->Pin)) ? 1 : 0;
}

static void DHT11_Delay_us(uint32_t us)
{
    uint32_t count;

    /*
     * This delay is only for initial testing.
     * It will be replaced by a hardware timer later.
     */
    count = (SystemCoreClock / 1000000U) * us / 5U;

    while (count--)
    {
        __NOP();
    }
}

static uint8_t DHT11_Wait_Pin_State(DHT11_Handle_t *dht11,
                                    uint8_t state,
                                    uint32_t timeout)
{
    while (DHT11_Read_Pin(dht11) != state)
    {
        if (timeout == 0)
        {
            return 0;
        }

        timeout--;

        DHT11_Delay_us(1);
    }

    return 1;
}

static uint8_t DHT11_Read_Bit(DHT11_Handle_t *dht11)
{
    uint8_t bit;

    /*
     * Each data bit starts with approximately 50 us LOW.
     */
    if (!DHT11_Wait_Pin_State(dht11, 0, 100))
    {
        return 0;
    }

    /*
     * Wait for HIGH pulse.
     */
    if (!DHT11_Wait_Pin_State(dht11, 1, 100))
    {
        return 0;
    }

    /*
     * Sample after approximately 40 us.
     *
     * 0 -> HIGH approximately 26-28 us
     * 1 -> HIGH approximately 70 us
     */
    DHT11_Delay_us(40);

    bit = DHT11_Read_Pin(dht11);

    /*
     * Wait until current bit is finished.
     */
    if (!DHT11_Wait_Pin_State(dht11, 0, 100))
    {
        return 0;
    }

    return bit;
}

DHT11_Status_t DHT11_Read(DHT11_Handle_t *dht11,
                          DHT11_Data_t *data)
{
    uint8_t buffer[5] = {0};
    uint8_t i;
    uint8_t j;

    if ((dht11 == 0) || (data == 0))
    {
        return DHT11_ERROR_TIMEOUT;
    }

    /*
     * MCU sends start signal.
     */
    DHT11_Pin_Output(dht11);

    DHT11_Pin_Low(dht11);

    /*
     * DHT11 requires at least 18 ms LOW.
     */
    DHT11_Delay_us(20000);

    /*
     * Release DATA line.
     */
    DHT11_Pin_High(dht11);
    DHT11_Pin_Input(dht11);

    /*
     * Wait for DHT11 response:
     *
     * LOW  ~80 us
     * HIGH ~80 us
     * LOW  ~50 us
     */
    if (!DHT11_Wait_Pin_State(dht11, 0, 200))
    {
        DHT11_Pin_Output(dht11);
        DHT11_Pin_High(dht11);

        return DHT11_ERROR_TIMEOUT;
    }

    if (!DHT11_Wait_Pin_State(dht11, 1, 200))
    {
        DHT11_Pin_Output(dht11);
        DHT11_Pin_High(dht11);

        return DHT11_ERROR_TIMEOUT;
    }

    if (!DHT11_Wait_Pin_State(dht11, 0, 200))
    {
        DHT11_Pin_Output(dht11);
        DHT11_Pin_High(dht11);

        return DHT11_ERROR_TIMEOUT;
    }

    /*
     * Read 40 bits.
     */
    for (i = 0; i < 5; i++)
    {
        for (j = 0; j < 8; j++)
        {
            buffer[i] <<= 1;

            if (DHT11_Read_Bit(dht11))
            {
                buffer[i] |= 1;
            }
        }
    }

    /*
     * Return DATA line to idle HIGH.
     */
    DHT11_Pin_Output(dht11);
    DHT11_Pin_High(dht11);

    /*
     * Verify checksum.
     */
    if ((uint8_t)(buffer[0] +
                  buffer[1] +
                  buffer[2] +
                  buffer[3]) != buffer[4])
    {
        return DHT11_ERROR_CHECKSUM;
    }

    data->humidity = buffer[0];
    data->temperature = buffer[2];

    return DHT11_OK;
}