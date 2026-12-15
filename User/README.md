# 指南者 SysTick 红绿灯 + 串口单字符命令

按原理图 `野火_指南者原理图_2020-05-06` 生成。SysTick 10µs 精准计时；串口发单个字符即可控制，无需回车。

## 串口命令（115200, 8N1, PA9=TX / PA10=RX, 板载 CH340G）

| 发送字符 | 动作 |
|---|---|
| `1` | 红灯/绿灯开始交替闪烁 |
| `2` | 灯全灭、停止闪烁 |
| `3` | 蜂鸣器持续响 |
| `4` | 蜂鸣器停止 |

每次收到命令会回显 `OK: ...`。其它字符原样回显。

## 红绿灯闪烁（SysTick 精准控制）

- 相位：红亮 500ms → 全灭 500ms → 绿亮 500ms → 全灭 500ms → 循环
- 时长在 `bsp_light.c` 的 `LIGHT_PHASE_MS` 修改；SysTick 10µs 计数保证精度

## 10µs 时基

- `SysTick_Config(SystemCoreClock / 100000)`：72MHz 时重装值 719，每 10µs 一次中断
- `Tick_GetUs10()` 为原始计数；500ms = 5000 tick

## 原理图引脚

- `PB5=R`、`PB0=G`、`PB1=B`，共阳极，**低电平亮**
- `BEEP=PA8`，**高电平响**
- `USART1`：PA9=TX、PA10=RX

## 中断

- `SysTick`：10µs 时基
- `USART1`：中断接收命令字符

## 文件

`main.c`、`stm32f10x_it.c`、`bsp_tick.c/.h`、`bsp_rgbled.c/.h`、
`bsp_light.c/.h`、`bsp_beep.c/.h`、`bsp_usart.c/.h`

上一版（七色轮流 500ms）备份在 `User\_bak_7cycle_20261215\`。
