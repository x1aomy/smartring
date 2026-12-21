#include "systick.h"

static volatile uint32_t g_ms = 0;

void delay_init(void)
{
    SystemCoreClockUpdate();
    /* 故意不启动 SysTick 中断, 也不使用 DWT 计数器。
       串口 ISP 下载后从 BootLoader 跳到用户程序时, 中断向量与内核
       调试计数器状态可能残留, 依赖它们会导致延时死循环、屏幕黑。
       这里全部改用纯软件循环延时, 与中断/DWT 完全无关, 最可靠。 */
}

/* 纯软件延时。72MHz 下 volatile 空循环约 4 个周期/次,
   n=12 约 1us。不依赖任何中断或硬件计数器。 */
void delay_us(uint32_t nus)
{
    volatile uint32_t n;
    while (nus--) {
        n = 12;
        while (n--) {
            __NOP();
        }
    }
}

void delay_ms(uint16_t nms)
{
    while (nms--) {
        g_ms++;
        delay_us(1000);
    }
}

/* 毫秒时基由 delay_ms 软件累加, 主循环每 10ms 调用一次 delay_ms(10),
   因此时钟正常走时, 且不依赖中断。 */
uint32_t Systick_GetMs(void)
{
    return g_ms;
}

/* 保留接口兼容: SysTick 中断即便误触发也只走空函数 */
void Systick_IncTick(void)
{
}
