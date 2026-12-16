/**
  ******************************************************************************
  * @file    User/bsp_dht11.h
  * @brief   DHT11 温湿度传感器驱动 + SysTick 精准延时 + USART1 发送辅助
  *
  * 硬件（野火「指南者」STM32F103VET6）：
  *   - DHT11 DATA : PE6    （原理图标注 DHT11/DS18B20 接口 U16，DATA=PE6）
  *   - USART1     : PA9(TX) / PA10(RX)，115200 8-N-1
  *
  * DHT11 时序依据：奥松 DHT11 说明书 2022-12 版 表7（单总线时序信号特性）
  *   - 主机起始拉低 Tbe = 18~30ms（本驱动用 20ms）
  *   - 主机释放 Tgo = 10~35us（本驱动用 30us）
  *   - 响应低 Trel = 83us，响应高 Treh = 87us
  *   - 数据位低 TLOW = 50~58us；位"0"高 TH0 = 23~27us；位"1"高 TH1 = 68~74us
  *   - 一次传 40bit，高位先传：湿度整数+湿度小数+温度整数+温度小数+校验和
  *   - 两次通信间隔 >= 2s
  *
  * SysTick 延时采用【轮询 COUNTFLAG】方式，不定义 SysTick_Handler，
  * 因此不会与 stm32f10x_it.c 里的同名空函数冲突。
  ******************************************************************************
  */
#ifndef __BSP_DHT11_H
#define __BSP_DHT11_H

#include "stm32f10x.h"

/* ---------------- DHT11 引脚配置（PE6） ---------------- */
#define DHT11_GPIO_PORT        GPIOE
#define DHT11_GPIO_CLK         RCC_APB2Periph_GPIOE
#define DHT11_GPIO_PIN         GPIO_Pin_6

/* ---------------- 数据结构 ---------------- */
typedef struct {
    uint8_t humi_int;    /* 湿度整数，%RH */
    uint8_t humi_dec;    /* 湿度小数 */
    uint8_t temp_int;    /* 温度整数，摄氏度 */
    uint8_t temp_dec;    /* 温度小数 */
    uint8_t temp_neg;    /* 1=负温度 */
} DHT11_Data_TypeDef;

/* ---------------- SysTick 精准延时（HCLK=72MHz，轮询，不开中断） ---------------- */
void     DHT11_SysTick_Init(void);
void     DHT11_SysTick_Update(void);   /* 主循环里调用，推进毫秒计数 */
uint32_t DHT11_GetMs(void);            /* 返回上电以来的毫秒数 */
void     DHT11_Delay_us(uint32_t us);
void     DHT11_Delay_ms(uint32_t ms);

/* ---------------- DHT11 ---------------- */
void    DHT11_Init(void);
uint8_t DHT11_Read(DHT11_Data_TypeDef *data);   /* 返回值：0=成功，1=失败 */

/* ---------------- USART1 发送辅助（115200 8N1） ---------------- */
void DHT11_USART1_Init(void);
void USART1_SendByte(uint8_t b);
void USART1_SendStr(const char *s);
void USART1_SendNum(uint16_t n);

#endif /* __BSP_DHT11_H */
