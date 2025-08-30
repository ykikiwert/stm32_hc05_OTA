#include "stm32f10x.h"                  // Device header
#include "../HARDWARE/TIM.h"
 
extern u16 USART2_RX_STA;   						//接收数据状态
void Timer_Init(uint16_t arr,uint16_t psc)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_InternalClockConfig(TIM4);                      //内部时钟，不写也可以，定时器上电后默认内部时钟
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;                  //1分频 
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;             //计数器模式，向上计数
	TIM_TimeBaseInitStruct.TIM_Period=arr;                             //ARR自动重装器的值
	TIM_TimeBaseInitStruct.TIM_Prescaler=psc;                          //PSC预分频器的值
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;               //重复计数器的值，高级定时器才有，直接给0即可
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStruct);
	
	TIM_ClearFlag (TIM4,TIM_FLAG_Update);
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);                            //使能中断输出信号
	                   //NVIC优先级分组
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel=TIM4_IRQn;                      //定时器4所在的通道
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;                // 抢占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;                       //响应优先级
	NVIC_Init(&NVIC_InitStructure);
	TIM_Cmd(TIM4, ENABLE);
}
void TIM4_IRQHandler(void)
{ 	
	if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)//是更新中断
	{	 			   
		USART2_RX_STA|=1<<15;	//标记接收完成
		TIM_ClearITPendingBit(TIM4, TIM_IT_Update  );  //清除TIMx更新中断标志    
		TIM4_Set(0);			//关闭TIM4  
	}	    
}
//设置TIM4的开关
//sta:0，关闭;1,开启;
void TIM4_Set(uint8_t sta)
{
	if(sta)
	{
       
		TIM_SetCounter(TIM4,0);//计数器清空
		TIM_Cmd(TIM4, ENABLE);  //使能TIMx	
	}
	else TIM_Cmd(TIM4, DISABLE);//关闭定时器4	   
}
