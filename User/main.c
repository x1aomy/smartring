/******************************************************************************
 * 文件名   : main.c
 * 平台     : 野火「指南者」STM32F103VET6（8MHz 外部晶振 -> 72MHz）
 * 库       : STM32F10x 标准外设库 V3.5 + Keil MDK5
 * 功能     : USART1 串口反馈主程序
 *            初始化各外设后，主循环只调用 USART1_Feedback_Process()，
 *            由 bsp_usart.c 完成接收、命令解析与周期上报。
 *
 * ---------------------------- 原理图依据 ----------------------------
 *  第 1 页：U2 = STM32F103VET6，PA9 = USART1_TX，PA10 = USART1_RX
 *  第 3 页：U6 = CH340G（USB 转串口）+ DTR/RTS 一键 ISP 下载电路
 *           CH340G.TXD -> PA10(USART1_RX)，CH340G.RXD <- PA9(USART1_TX)
 *           => 插上 USB Mini 线，电脑识别到 USB-COM 口即可通信
 *  第 2 页：RGB 灯共阳极接 3V3，PB5=红、PB0=绿、PB1=蓝，低电平点亮
 *  第 3 页：BEEP 经 Q4(S8050) 驱动，PA8 高电平响
 *
 * 串口参数 : 115200, 8 数据位, 1 停止位, 无校验
 * 命令（回车换行结尾，大小写不敏感，详见 README.md）：
 *   ? / HELP / PING / ECHO <文本> / STATUS / AUTO <毫秒>
 *   LED OFF|RED|GREEN|BLUE|YELLOW|CYAN|MAGENTA|WHITE / BEEP ON|OFF
 *
 * 注意 : USART1 中断服务函数在 stm32f10x_it.c 中，调用 USART1_RX_ISR();
 *        本文件不要再定义 USART1_IRQHandler，否则链接时报重复定义。
 ******************************************************************************/

#include "stm32f10x.h"
#include "bsp_usart.h"
#include "bsp_rgbled.h"
#include "bsp_beep.h"
#include "bsp_tick.h"

int main(void)
{
    /* 中断分组：抢占优先级 2 位、响应优先级 2 位 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    /* 板载外设初始化 */
    RGBLED_Init();                /* PB5/PB0/PB1，共阳极，高电平灭 */
    BEEP_Init();                  /* PA8，低电平不响 */
    Tick_Init();                  /* TIM2 1ms 时基，供状态和周期上报计时 */

    /* 串口反馈：PA9=TX、PA10=RX，115200 8N1，中断接收 */
    USART1_Feedback_Init();

    /* 主循环：处理接收行 + 周期上报 */
    while (1) {
        USART1_Feedback_Process();
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    /* 参数断言失败，停在这里方便调试 */
    while (1) {
    }
}
#endif
