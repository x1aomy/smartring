/******************************************************************************
 * 文件名   : bsp_usart.c
 * 平台     : 野火「指南者」STM32F103VET6
 * 功能     : USART1 串口反馈（回显 + 命令控制 + 周期上报）
 *
 * 原理图依据：
 *   PA9 = USART1_TX，PA10 = USART1_RX，板载 CH340G 转 USB-COM
 *   串口参数 115200, 8N1
 *
 * 命令（回车换行结尾，大小写不敏感）：
 *   ? / HELP                  帮助
 *   PING                      回复 PONG
 *   ECHO <文本>               原样回显
 *   STATUS                    运行状态
 *   AUTO <毫秒>               周期上报间隔，0=关闭
 *   LED OFF|RED|GREEN|BLUE|YELLOW|CYAN|MAGENTA|WHITE
 *                             控制板载 RGB 灯（低电平亮）
 *   BEEP ON|OFF               控制蜂鸣器（PA8 高电平响）
 *   其他任意文本              以 "ECHO: 原文" 返回
 ******************************************************************************/

#include "bsp_usart.h"
#include "bsp_rgbled.h"
#include "bsp_beep.h"
#include "bsp_tick.h"
#include <string.h>

#define RX_RING_SIZE        128U
#define LINE_SIZE           64U
#define DEFAULT_AUTO_MS     2000U

/* ---------------------- 接收缓冲 ---------------------- */
static volatile uint8_t  s_rx_ring[RX_RING_SIZE];
static volatile uint16_t s_rx_head = 0;
static volatile uint16_t s_rx_tail = 0;
static volatile uint32_t s_rx_bytes = 0;
static volatile uint32_t s_rx_drop = 0;

static char     s_line[LINE_SIZE];
static uint8_t  s_line_len = 0;
static uint8_t  s_line_overflow = 0;
static char     s_last_cmd[32] = {0};

/* ---------------------- 状态 ---------------------- */
static uint8_t  s_color_mask = 0;
static uint32_t s_auto_ms = DEFAULT_AUTO_MS;
static uint32_t s_last_auto = 0;

/* ======================= 小工具 ======================= */

static char upper_char(char c)
{
    if (c >= 'a' && c <= 'z') {
        return (char)(c - ('a' - 'A'));
    }
    return c;
}

static uint8_t str_ieq(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (upper_char(*a) != upper_char(*b)) {
            return 0U;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0') ? 1U : 0U;
}

static uint8_t str_istart(const char *s, const char *prefix)
{
    while (*prefix != '\0') {
        if (*s == '\0' || upper_char(*s) != upper_char(*prefix)) {
            return 0U;
        }
        s++;
        prefix++;
    }
    return 1U;
}

static const char *skip_spaces(const char *s)
{
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    return s;
}

static char *trim(char *s)
{
    char *end;
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    end = s + strlen(s);
    while (end > s && (end[-1] == ' ' || end[-1] == '\t')) {
        end--;
    }
    *end = '\0';
    return s;
}

static void save_last_cmd(const char *s)
{
    uint8_t i = 0;
    while (s[i] != '\0' && i < (sizeof(s_last_cmd) - 1U)) {
        s_last_cmd[i] = s[i];
        i++;
    }
    s_last_cmd[i] = '\0';
}

static const char *color_name(uint8_t mask)
{
    switch (mask) {
        case 0U:                          return "OFF";
        case COLOR_R:                     return "RED";
        case COLOR_G:                     return "GREEN";
        case COLOR_B:                     return "BLUE";
        case COLOR_YELLOW:                return "YELLOW";
        case COLOR_CYAN:                  return "CYAN";
        case COLOR_MAGENTA:               return "MAGENTA";
        case COLOR_WHITE:                 return "WHITE";
        default:                          return "CUSTOM";
    }
}

/* ======================= 串口发送 ======================= */

static void uart_putc(char c)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {
        /* wait */
    }
    USART_SendData(USART1, (uint16_t)c);
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s);
        s++;
    }
}

static void uart_put_u32(uint32_t value)
{
    char buf[11];
    uint8_t i = 0;
    uint8_t j;

    if (value == 0U) {
        uart_putc('0');
        return;
    }
    while (value > 0U && i < 10U) {
        buf[i] = (char)('0' + (uint8_t)(value % 10U));
        i++;
        value /= 10U;
    }
    for (j = i; j > 0U; j--) {
        uart_putc(buf[j - 1U]);
    }
}

/* ======================= 命令处理 ======================= */

static void print_help(void)
{
    uart_puts("=== HELP ===\r\n");
    uart_puts("? / HELP       show this help\r\n");
    uart_puts("PING           reply PONG\r\n");
    uart_puts("ECHO <text>    echo text back\r\n");
    uart_puts("STATUS         show runtime status\r\n");
    uart_puts("AUTO <ms>      periodic report, 0=off\r\n");
    uart_puts("LED OFF|RED|GREEN|BLUE|YELLOW|CYAN|MAGENTA|WHITE\r\n");
    uart_puts("BEEP ON|OFF    buzzer control\r\n");
    uart_puts("any other text will be echoed back\r\n");
}

static void print_status(void)
{
    uart_puts("STATUS: uptime=");
    uart_put_u32(Tick_GetMs() / 1000U);
    uart_puts("s rx=");
    uart_put_u32(s_rx_bytes);
    uart_puts(" drop=");
    uart_put_u32(s_rx_drop);
    uart_puts(" led=");
    uart_puts(color_name(s_color_mask));
    uart_puts(" beep=");
    uart_puts(BEEP_IsOn() != 0U ? "ON" : "OFF");
    uart_puts(" auto=");
    uart_put_u32(s_auto_ms);
    uart_puts("ms last=");
    uart_puts(s_last_cmd[0] != '\0' ? s_last_cmd : "-");
    uart_puts("\r\n");
}

static void auto_report(void)
{
    uart_puts("AUTO: uptime=");
    uart_put_u32(Tick_GetMs() / 1000U);
    uart_puts("s led=");
    uart_puts(color_name(s_color_mask));
    uart_puts(" rx=");
    uart_put_u32(s_rx_bytes);
    uart_puts("\r\n");
}

static void cmd_process(char *cmd)
{
    const char *arg;
    const char *p;
    uint8_t mask;
    uint32_t v;

    cmd = trim(cmd);
    if (*cmd == '\0') {
        return;
    }
    save_last_cmd(cmd);

    if (str_ieq(cmd, "?") || str_ieq(cmd, "HELP")) {
        print_help();
        return;
    }

    if (str_ieq(cmd, "PING")) {
        uart_puts("PONG\r\n");
        return;
    }

    if (str_ieq(cmd, "STATUS")) {
        print_status();
        return;
    }

    if (str_istart(cmd, "ECHO")) {
        p = skip_spaces(cmd + 4);
        uart_puts("ECHO: ");
        uart_puts(p);
        uart_puts("\r\n");
        return;
    }

    if (str_istart(cmd, "AUTO")) {
        p = skip_spaces(cmd + 4);
        v = 0U;
        while (*p >= '0' && *p <= '9') {
            v = v * 10U + (uint32_t)(*p - '0');
            p++;
        }
        s_auto_ms = v;
        s_last_auto = Tick_GetMs();
        uart_puts("OK: AUTO=");
        uart_put_u32(v);
        uart_puts("ms\r\n");
        return;
    }

    if (str_istart(cmd, "LED")) {
        arg = skip_spaces(cmd + 3);
        if (*arg == '\0') {
            uart_puts("LED: LED OFF|RED|GREEN|BLUE|YELLOW|CYAN|MAGENTA|WHITE\r\n");
            return;
        }

        if (str_ieq(arg, "OFF")) {
            mask = 0U;
        } else if (str_ieq(arg, "RED")) {
            mask = COLOR_R;
        } else if (str_ieq(arg, "GREEN")) {
            mask = COLOR_G;
        } else if (str_ieq(arg, "BLUE")) {
            mask = COLOR_B;
        } else if (str_ieq(arg, "YELLOW")) {
            mask = COLOR_YELLOW;
        } else if (str_ieq(arg, "CYAN")) {
            mask = COLOR_CYAN;
        } else if (str_ieq(arg, "MAGENTA")) {
            mask = COLOR_MAGENTA;
        } else if (str_ieq(arg, "WHITE") || str_ieq(arg, "ON")) {
            mask = COLOR_WHITE;
        } else {
            uart_puts("ERR: unknown color\r\n");
            return;
        }

        s_color_mask = mask;
        RGBLED_SetColor(mask);
        uart_puts("OK: LED=");
        uart_puts(color_name(mask));
        uart_puts("\r\n");
        return;
    }

    if (str_istart(cmd, "BEEP")) {
        arg = skip_spaces(cmd + 4);
        if (str_ieq(arg, "ON")) {
            BEEP_On();
            uart_puts("OK: BEEP=ON\r\n");
            return;
        }
        if (str_ieq(arg, "OFF")) {
            BEEP_Off();
            uart_puts("OK: BEEP=OFF\r\n");
            return;
        }
        uart_puts("BEEP: BEEP ON|OFF\r\n");
        return;
    }

    /* 默认：原样回显 */
    uart_puts("ECHO: ");
    uart_puts(cmd);
    uart_puts("\r\nTIP: type HELP for commands\r\n");
}

/* ======================= 对外接口 ======================= */

void USART1_Feedback_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    /* PA9 = USART1_TX，复用推挽 */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* PA10 = USART1_RX，浮空输入 */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate            = USART1_BAUD;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1U;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1U;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    USART_Cmd(USART1, ENABLE);

    s_last_auto = Tick_GetMs();

    uart_puts("\r\n=== USART1 Feedback Ready ===\r\n");
    uart_puts("115200 8N1  PA9=TX PA10=RX  Type HELP\r\n");
}

void USART1_Feedback_Process(void)
{
    uint8_t c;

    while (s_rx_tail != s_rx_head) {
        c = s_rx_ring[s_rx_tail];
        s_rx_tail = (uint16_t)((s_rx_tail + 1U) % RX_RING_SIZE);

        if (c == '\r') {
            continue;
        }

        if (c == '\n') {
            if (s_line_len > 0U) {
                s_line[s_line_len] = '\0';
                if (s_line_overflow) {
                    uart_puts("ERR: line too long\r\n");
                } else {
                    cmd_process(s_line);
                }
            }
            s_line_len = 0;
            s_line_overflow = 0;
        } else if (c == '\b' || c == 0x7FU) {
            if (s_line_len > 0U) {
                s_line_len--;
            }
        } else if (c >= 0x20U && c < 0x7FU) {
            if (s_line_len < (LINE_SIZE - 1U)) {
                s_line[s_line_len] = (char)c;
                s_line_len++;
            } else {
                s_line_overflow = 1;
            }
        }
    }

    if (s_auto_ms > 0U && (uint32_t)(Tick_GetMs() - s_last_auto) >= s_auto_ms) {
        s_last_auto = Tick_GetMs();
        auto_report();
    }
}

void USART1_RX_ISR(void)
{
    uint16_t data;
    uint16_t next;

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) {
        data = USART_ReceiveData(USART1);   /* 读 DR 清 RXNE */
        next = (uint16_t)((s_rx_head + 1U) % RX_RING_SIZE);
        if (next != s_rx_tail) {
            s_rx_ring[s_rx_head] = (uint8_t)data;
            s_rx_head = next;
            s_rx_bytes++;
        } else {
            s_rx_drop++;
        }
    }
}
