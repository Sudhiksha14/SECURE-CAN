/*
 * dht.c
 *
 *  Created on: Sep 20, 2026
 *      Author: kf_20
 */


#include "dht.h"

#define DHT_PORT GPIOB
#define DHT_PIN GPIO_PIN_10

static void SetOutput(void)
{
    GPIO_InitTypeDef GPIO_InitStruct={0};
    GPIO_InitStruct.Pin=DHT_PIN;
    GPIO_InitStruct.Mode=GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT_PORT,&GPIO_InitStruct);
}

static void SetInput(void)
{
    GPIO_InitTypeDef GPIO_InitStruct={0};
    GPIO_InitStruct.Pin=DHT_PIN;
    GPIO_InitStruct.Mode=GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull=GPIO_NOPULL;
    HAL_GPIO_Init(DHT_PORT,&GPIO_InitStruct);
}

void DHT_Init(void)
{
}

static uint8_t ReadBit(void)
{
    while(!HAL_GPIO_ReadPin(DHT_PORT,DHT_PIN));
    uint32_t t=HAL_GetTick();
    while(HAL_GPIO_ReadPin(DHT_PORT,DHT_PIN));
    return ((HAL_GetTick()-t)>0);
}

uint8_t DHT_Read(uint8_t *temperature,uint8_t *humidity)
{
    uint8_t data[5]={0};

    SetOutput();
    HAL_GPIO_WritePin(DHT_PORT,DHT_PIN,GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT_PORT,DHT_PIN,GPIO_PIN_SET);

    SetInput();

    while(HAL_GPIO_ReadPin(DHT_PORT,DHT_PIN));

    for(int j=0;j<5;j++)
    {
        for(int i=0;i<8;i++)
            data[j]=(data[j]<<1)|ReadBit();
    }

    if((data[0]+data[1]+data[2]+data[3])==data[4])
    {
        *humidity=data[0];
        *temperature=data[2];
        return 1;
    }

    return 0;
}
