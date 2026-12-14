# 指南者 USART1 串口反馈示例

基于原理图 `野火_指南者原理图_2020-05-06`：主控 STM32F103VET6，
板载 CH340G 把 USB 口转成串口，接到 **USART1（PA9=TX、PA10=RX）**。

## 串口参数

- 波特率 **115200**，8 数据位，1 停止位，无校验
- 串口助手请勾选“发送新行”（命令以回车换行结尾）

## 命令（大小写不敏感）

| 命令 | 作用 |
|---|---|
| `?` / `HELP` | 打印帮助 |
| `PING` | 回复 `PONG` |
| `ECHO <文本>` | 原样回显文本 |
| `STATUS` | 运行时间、接收字节数、灯/蜂鸣器状态 |
| `AUTO <毫秒>` | 周期上报间隔，`0` 关闭，默认 2000ms |
| `LED OFF\|RED\|GREEN\|BLUE\|YELLOW\|CYAN\|MAGENTA\|WHITE` | 控制板载 RGB 灯 |
| `BEEP ON\|OFF` | 控制蜂鸣器 |
| 其他任意文本 | 以 `ECHO: 原文` 返回 |

示例：发送 `LED RED` 红灯亮并回 `OK: LED=RED`；发送 `hello` 回 `ECHO: hello`。

## 引脚与中断

- `PA9=USART1_TX`、`PA10=USART1_RX`，中断 `USART1_IRQn` 在 `stm32f10x_it.c` 中调用 `USART1_RX_ISR()`
- `TIM2_IRQn`：1ms 时基，用于运行时间和周期上报
- `PB5=R`、`PB0=G`、`PB1=B`，共阳极，**低电平亮**
- `BEEP=PA8`，**高电平响**

## 本目录文件

- `main.c`：初始化后循环调用 `USART1_Feedback_Process()`
- `bsp_usart.c/.h`：USART1 初始化、环形缓冲接收、命令解析、周期上报
- `stm32f10x_it.c`：加入 `USART1_IRQHandler`
- `SerialFeedback.hex`：Keil 编译通过的固件，可直接烧录（已按最新版本重新生成）
- `_bak_standalone_usart_20261214/`：旧版独立式 `main.c` 与旧 hex 的备份

工程文件已加入 `stm32f10x_usart.c`、`bsp_usart.c`、`bsp_color.c`，
并移除了工程里已不存在的 `bsp_rhythm.c` 引用。
`main.c` 只做初始化 + 主循环，`USART1_IRQHandler` 只在 `stm32f10x_it.c` 中定义一次，
避免旧版 `main.c` 与中断文件重复定义导致链接失败。
Keil 工程 linker 的 Misc controls 已设为 `--entry Reset_Handler`，
避免默认 `--entry 0x08000000` 引起的 L6204E 链接错误。
`build_usart.log` 是最后一次编译日志，`build_verify.log` / `build_toolchain.log`
是命令行重新编译、链接、生成 hex 的验证记录（0 Error）。
