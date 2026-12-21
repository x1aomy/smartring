#include "stm32f10x.h"
#include "stdio.h"
#include "systick.h"
#include "usart.h"
#include "dht11.h"
#include "lcd.h"
#include "font_cn.h"
#include "font_ext.h"
#include "touch.h"
#include "mpu6050.h"
#include "pedometer.h"
#include "misc.h"

/* ============================================================
 * 智能手环 / 环境监测 - STM32F103VET6 (野火 指南者)
 * 硬件:
 *   - DHT11      : PE6 (原理图第3页 DHT11/DS18B20 接口)
 *   - MPU6050    : 模拟 IIC, SCL=PB6, SDA=PB7 (不使用硬件 IIC)
 *   - LCD        : FSMC 并口 ILI9341 3.2寸, 复位 PE1, 背光 PD12
 *   - 触摸       : 电阻触摸, 点击切换界面
 * 功能:
 *   1) 读取 DHT11 温湿度并在 LCD 显示
 *   2) 读取 MPU6050 三轴加速度, 晃动计步(基础计步, 不做步态识别)
 *   3) 温湿度与步数在同一 LCD 界面展示
 * ============================================================ */

#define PAGE_MAIN       0       /* 主页: 温湿度 + 步数 */
#define PAGE_SENSOR     1       /* 详情页: 三轴加速度 */

/* 界面文字 (原字库 font_cn) */
static const uint8_t txt_title_main[] = {
    CN(CN_ZHI), CN(CN_NENG), CN(CN_SHOU), CN(CN_HUAN), 0
};
static const uint8_t txt_title_sensor[] = {
    CN(CN_JIAN2), CN(CN_CE), CN(CN_HUAN), CN(CN_JIAN), 0
};
static const uint8_t txt_temp[] = { CN(CN_WEN), CN(CN_DU), ':', 0 };
static const uint8_t txt_humi[] = { CN(CN_SHI2), CN(CN_DU), ':', 0 };

/* 扩展字库 font_ext 文字 */
static const uint8_t txt_steps[]   = { EXT(EXT_BU), EXT(EXT_SHU), ':', 0 };            /* 步数: */
static const uint8_t txt_shake[]   = { EXT(EXT_HUANG), EXT(EXT_DONG), EXT(EXT_JI), EXT(EXT_BU) }; /* 晃动计步 */
static const uint8_t txt_accel[]   = { EXT(EXT_SAN), EXT(EXT_ZHOU), EXT(EXT_JIA), EXT(EXT_SU), CN(CN_DU) }; /* 三轴加速度 */
static const uint8_t txt_axis_x[]  = { 'X', EXT(EXT_ZHOU), ':', 0 };
static const uint8_t txt_axis_y[]  = { 'Y', EXT(EXT_ZHOU), ':', 0 };
static const uint8_t txt_axis_z[]  = { 'Z', EXT(EXT_ZHOU), ':', 0 };

static void DrawHeader(const uint8_t *title, const char *counter)
{
    LCD_FillRect(0, 0, LCD_W - 1, 31, NAVY);
    LCD_ShowExtText(10, 8, title, WHITE, NAVY);
    LCD_ShowString(268, 10, counter, WHITE, NAVY);
    LCD_FillRect(0, 31, LCD_W - 1, 33, GRAY);
}

static void DrawFooter(const uint8_t *tip)
{
    LCD_FillRect(0, 226, LCD_W - 1, LCD_H - 1, NAVY);
    LCD_ShowExtText(96, 227, tip, WHITE, NAVY);
}

/* 主页: 温度 / 湿度 / 步数 */
static void DrawPageMain(DHT11_Data *dht, uint8_t dht_ok,
                         uint32_t steps, uint16_t accel_mg, uint8_t mpu_ok)
{
    char buf[24];

    LCD_Clear(0xF7DE);
    DrawHeader(txt_title_main, "1/2");

    /* 温度卡片 */
    LCD_FillRect(8, 42, 152, 132, WHITE);
    LCD_DrawRect(8, 42, 152, 132, LIGHTBLUE);
    LCD_ShowText(18, 50, txt_temp, RED, WHITE);
    if (dht_ok) {
        sprintf(buf, "%2d.%d", dht->temp_int, dht->temp_dec);
        LCD_ShowStringScale(18, 76, buf, 3, RED, WHITE);
        LCD_ShowStringScale(122, 86, "C", 2, RED, WHITE);
    } else {
        LCD_ShowStringScale(18, 76, "--.-", 3, GRAY, WHITE);
    }

    /* 湿度卡片 */
    LCD_FillRect(160, 42, 311, 132, WHITE);
    LCD_DrawRect(160, 42, 311, 132, LIGHTBLUE);
    LCD_ShowText(170, 50, txt_humi, BLUE, WHITE);
    if (dht_ok) {
        sprintf(buf, "%2d.%d", dht->humi_int, dht->humi_dec);
        LCD_ShowStringScale(170, 76, buf, 3, BLUE, WHITE);
        LCD_ShowStringScale(274, 86, "%", 2, BLUE, WHITE);
    } else {
        LCD_ShowStringScale(170, 76, "--.-", 3, GRAY, WHITE);
    }

    /* 步数大卡片 */
    LCD_FillRect(8, 140, 311, 222, WHITE);
    LCD_DrawRect(8, 140, 311, 222, LIGHTBLUE);
    LCD_ShowExtText(18, 148, txt_steps, NAVY, WHITE);
    sprintf(buf, "%lu", (unsigned long)steps);
    LCD_ShowStringScale(96, 168, buf, 4, ORANGE, WHITE);
    LCD_ShowString(282, 196, "STEP", GRAY, WHITE);

    /* MPU6050 状态 */
    if (mpu_ok) {
        LCD_ShowString(232, 150, "MPU:OK", GREEN, WHITE);
    } else {
        LCD_ShowString(232, 150, "MPU:--", RED, WHITE);
    }
    sprintf(buf, "a=%4dmg", accel_mg);
    LCD_ShowString(232, 196, buf, GRAY, WHITE);

    DrawFooter(txt_shake);
}

/* 详情页: 三轴加速度 */
static void DrawPageSensor(MPU6050_Data *acc, uint32_t steps, uint8_t mpu_ok)
{
    char buf[24];

    LCD_Clear(0xF7DE);
    DrawHeader(txt_title_sensor, "2/2");

    LCD_FillRect(8, 42, 311, 176, WHITE);
    LCD_DrawRect(8, 42, 311, 176, LIGHTBLUE);
    LCD_ShowExtText(18, 50, txt_accel, NAVY, WHITE);

    if (mpu_ok) {
        LCD_ShowExtText(24, 78, txt_axis_x, RED, WHITE);
        sprintf(buf, "%6d", acc->ax);
        LCD_ShowString(120, 78, buf, BLACK, WHITE);

        LCD_ShowExtText(24, 104, txt_axis_y, GREEN, WHITE);
        sprintf(buf, "%6d", acc->ay);
        LCD_ShowString(120, 104, buf, BLACK, WHITE);

        LCD_ShowExtText(24, 130, txt_axis_z, BLUE, WHITE);
        sprintf(buf, "%6d", acc->az);
        LCD_ShowString(120, 130, buf, BLACK, WHITE);
    } else {
        LCD_ShowString(24, 90, "MPU6050 not found", RED, WHITE);
    }

    LCD_ShowExtText(24, 196, txt_steps, ORANGE, 0xF7DE);
    sprintf(buf, "%lu", (unsigned long)steps);
    LCD_ShowString(96, 196, buf, ORANGE, 0xF7DE);

    DrawFooter(txt_shake);
}

int main(void)
{
    DHT11_Data dht;
    MPU6050_Data acc;
    uint8_t ret;
    uint8_t dht_ok = 0;
    uint8_t mpu_ok = 0;
    uint8_t page = PAGE_MAIN;
    uint8_t redraw = 1;
    uint16_t guard;
    uint32_t last_dht_ms = 0;
    uint32_t last_acc_ms = 0;
    uint32_t last_redraw_ms = 0;

    SystemCoreClockUpdate();

    /* ISP 下载后从 BootLoader 直接跳到用户程序时, 外设/内核状态残留
       会导致屏幕异常; 用 SRAM 标志自动软件复位一次, 等效于按一次 RESET。
       SRAM 地址 0x20007000 在栈/堆之外, 软件复位后内容保持。 */
    {
        volatile uint32_t *pMagic = (volatile uint32_t *)0x20007000UL;
        if (*pMagic != 0x5AA5A5A5UL) {
            *pMagic = 0x5AA5A5A5UL;
            NVIC_SystemReset();
            while (1) { }
        }
        *pMagic = 0UL;
    }

    /* 清掉残留的 SysTick 与内核挂起位, 向量表切回 Flash */
    SysTick->CTRL = 0UL;
    SysTick->LOAD = 0UL;
    SysTick->VAL  = 0UL;
    SCB->ICSR = (1UL << 27) | (1UL << 25);
    SCB->VTOR = 0x08000000UL;

    delay_init();
    USART1_Init(115200);
    LCD_Init();
    GPIO_SetBits(GPIOD, GPIO_Pin_12);   /* 确认背光打开 */
    delay_ms(20);

    DHT11_Init();
    TP_Init();

    mpu_ok = (MPU6050_Init() == 0) ? 1 : 0;
    Pedometer_Init();

    printf("Smart band ready: ILI9341 + DHT11 + MPU6050(soft IIC PB6/PB7)\r\n");
    printf("MPU6050 %s\r\n", mpu_ok ? "OK" : "NOT FOUND");

    while (1) {
        /* 强制保持背光, 防止 ISP 跳转后状态异常 */
        GPIO_SetBits(GPIOD, GPIO_Pin_12);

        /* 触摸翻页 */
        if (TP_PenDown()) {
            delay_ms(30);
            if (TP_PenDown()) {
                page ^= 1;
                redraw = 1;
                guard = 0;
                while (TP_PenDown() && guard++ < 200) {
                    delay_ms(10);
                }
                delay_ms(80);
            }
        }

        /* 每 2 秒读一次 DHT11 */
        if ((uint32_t)(Systick_GetMs() - last_dht_ms) >= 2000) {
            last_dht_ms = Systick_GetMs();
            ret = DHT11_Read(&dht);
            dht_ok = (ret == 0) ? 1 : 0;
            redraw = 1;
        }

        /* 每 20ms 采样一次 MPU6050 并更新计步 */
        if (mpu_ok && (uint32_t)(Systick_GetMs() - last_acc_ms) >= 20) {
            last_acc_ms = Systick_GetMs();
            MPU6050_ReadAccel(&acc);
            Pedometer_Update(&acc);
        }

        /* 每 200ms 刷新一次显示, 或状态变化时刷新 */
        if (redraw || (uint32_t)(Systick_GetMs() - last_redraw_ms) >= 200) {
            last_redraw_ms = Systick_GetMs();
            redraw = 0;
            if (page == PAGE_MAIN) {
                DrawPageMain(&dht, dht_ok,
                             Pedometer_GetSteps(),
                             Pedometer_GetMagnitude(), mpu_ok);
            } else {
                DrawPageSensor(&acc, Pedometer_GetSteps(), mpu_ok);
            }
        }

        delay_ms(10);
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    while (1);
}
#endif
