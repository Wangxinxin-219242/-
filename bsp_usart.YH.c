#include "bsp_usart.h"

/**
  * @brief  配置嵌套向量中断控制器 NVIC
  */
static void NVIC_Configuration(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    /* 嵌套向量中断控制器组选择 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    /* 配置 USART 为中断源 */
    NVIC_InitStructure.NVIC_IRQChannel = DEBUG_USART_IRQ;
    /* 抢断优先级为 1 */
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    /* 子优先级为 1 */
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    /* 使能中断 */
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    /* 初始化配置 NVIC */
    NVIC_Init(&NVIC_InitStructure);
}

/**
  * @brief  USART GPIO 配置，工作参数配置
  */
void USART1_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    /* 打开串口 GPIO 的时钟 */
    DEBUG_USART_GPIO_APBxClkCmd(DEBUG_USART_GPIO_CLK, ENABLE);

    /* 打开串口外设的时钟 */
    DEBUG_USART_APBxClkCmd(DEBUG_USART_CLK, ENABLE);

    /* 将 USART Tx 的 GPIO 配置为推挽复用 */
    GPIO_InitStructure.GPIO_Pin = DEBUG_USART_TX_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DEBUG_USART_TX_GPIO_PORT, &GPIO_InitStructure);

    /* 将 USART Rx 的 GPIO 配置为浮空输入 */
    GPIO_InitStructure.GPIO_Pin = DEBUG_USART_RX_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DEBUG_USART_RX_GPIO_PORT, &GPIO_InitStructure);

    /* 配置串口的工作参数 */
    USART_InitStructure.USART_BaudRate = DEBUG_USART_BAUDRATE;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(DEBUG_USARTx, &USART_InitStructure);

    /* 配置串口中断 */
    NVIC_Configuration();

    /* 使能串口接收中断 */
    USART_ITConfig(DEBUG_USARTx, USART_IT_RXNE, ENABLE);

    /* 使能串口 */
    USART_Cmd(DEBUG_USARTx, ENABLE);
}

/**
  * @brief  发送一个字节
  */
void USART1_SendByte(uint8_t ch)
{
    USART_SendData(DEBUG_USARTx, (uint16_t)ch);

    /* 等待发送完成 */
    while (USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET)
    {
    }
}

/**
  * @brief  发送字符串
  */
void USART1_SendStr(const uint8_t *str)
{
    while (*str != '\0')
    {
        USART1_SendByte(*str++);
    }
}

/**
  * @brief  串口中断服务函数：收到一个字符立即回发一个字符
  */
void DEBUG_USART_IRQHandler(void)
{
    uint8_t ch;

    /* 检查是否为接收中断 */
    if (USART_GetITStatus(DEBUG_USARTx, USART_IT_RXNE) != RESET)
    {
        /* 读取接收到的数据（读 DR 会自动清除 RXNE 标志） */
        ch = (uint8_t)USART_ReceiveData(DEBUG_USARTx);

        /* 原样回发，实现“发一个字符反馈一个字符” */
        USART1_SendByte(ch);
    }

    /* 处理溢出错误：读 SR 后再读 DR 可清除 ORE 标志 */
    if (USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_ORE) != RESET)
    {
        (void)USART_ReceiveData(DEBUG_USARTx);
    }
}
