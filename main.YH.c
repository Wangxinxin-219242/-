#include "stm32f10x.h"
#include "bsp_usart.h"


  * @brief  主函数：USART1 中断回显
  *         上位机（野火调试助手）每发送一个字符，STM32 立即回发同一个字符
  *         串口参数：115200, 8 数据位, 1 停止位, 无校验, 无流控
  */
int main(void)
{
    /* 初始化 USART1：PA9-TX, PA10-RX, 115200-8-N-1 */
    USART1_Config();

    /* 可选：发送上电提示信息 */
    USART1_SendStr((const uint8_t *)"USART1 echo ready.\r\n");

    /* 所有工作都在串口接收中断中完成，主循环空转即可 */
    while (1)
    {
    }
}
