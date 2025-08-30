#include "stm32f10x.h"                  // Device header
#include "../HARDWARE/HC05.h"
uint8_t HC05_Init(void);
uint8_t retry=10,t;
uint8_t temp=1;
uint8_t HC05_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;                     //PA11   
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;                           //对应STATE的输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;         //对应EN的输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOA,ENABLE);
}

