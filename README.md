# smartring

野火指南者（STM32F103VET6）蜂鸣器例程：循环播放三声提示音。

## 硬件

| 项目 | 说明 |
| --- | --- |
| 控制引脚 | PA8 |
| 驱动方式 | Q4 S8050 三极管驱动 |
| 有效电平 | 高电平响，低电平停 |

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `main.c` | 主程序：SysTick 轮询延时 + 蜂鸣器鸣叫时序 |
| `bsp_beep.c` | `BEEP_Init()`：PA8 配置为 50MHz 推挽输出 |
| `bsp_beep.h` | 引脚宏定义与 `BEEP_ON()` / `BEEP_OFF()` 接口 |

## 依赖

- 仅依赖 `stm32f10x.h`，标准库工程与寄存器工程均可直接编译
- 延时基于 `SystemCoreClock`，72MHz 时 1ms 计数值为 72000

## 鸣叫时序（`BEEP_Play()`）

依次调用 `BEEP_Short()`、`BEEP_Short()`、`BEEP_Long()`，之后停 1.5s 进入下一轮。
只想响一遍，把 `while (1)` 里的 `BEEP_Play()` 移到循环外即可。

## 编译

Keil MDK 或 arm-none-eabi-gcc 工程均可：把 `main.c`、`bsp_beep.c`、`bsp_beep.h` 加入工程，并将 `bsp_beep.h` 所在目录加入头文件搜索路径。
