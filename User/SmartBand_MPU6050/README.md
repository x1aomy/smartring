# 智能手环 / 环境监测工程（STM32F103VET6 · 野火指南者）

Keil MDK5 可编译完整工程，已实际编译验证：**0 Error, 0 Warning**，可直接烧录。

## 一、功能

1. 读取 DHT11 温湿度并在 LCD 显示（每 2 秒刷新一次）。
2. 读取 MPU6050 三轴加速度，实现**晃动计步**（基础效果：晃动开发板即计步，不强制步态识别）。
3. 温湿度、步数在 LCD 同一界面展示；触摸屏幕切换到"三轴加速度"详情页。

## 二、硬件接线（依据原理图 `野火_指南者原理图_2020-05-06`）

| 模块 | 信号 | 单片机引脚 | 说明 |
|------|------|-----------|------|
| DHT11 | DATA | **PE6** | 原理图第 3 页 "DHT11/DS18B20 接口"，板上默认未焊，需外接 |
| MPU6050 | SCL | **PB6** | 模拟 IIC（软件 I2C），**不使用硬件 IIC** |
| MPU6050 | SDA | **PB7** | 模拟 IIC（软件 I2C），PB6/PB7 板上有 4.7k 上拉 |
| MPU6050 | VCC/GND | 3.3V / GND | 模块供电 |
| LCD | FSMC 并口 | 复位 PE1，背光 PD12 | ILI9341 3.2 寸，原理图第 5 页液晶接口 |
| 触摸屏 | XPT2046 | DCLK-PE0, DIN-PE2, DOUT-PE3, CS-PD13, PENIRQ-PE4 | 点击翻页 |

> 注意：硬件 IIC（I2C1）被板上 EEPROM（AT24C02，同样挂在 PB6/PB7）占用，
> 本工程用普通 GPIO 模拟 IIC 时序操作 MPU6050，符合"不使用硬件 IIC"的要求。
> MPU6050 的 AD0 引脚接低，7 位地址 0x68（写 0xD0 / 读 0xD1）。

## 三、计步算法说明

文件：`Project/Driver/pedometer.c`

- 采样：主循环每 20ms 读一次三轴加速度。
- 合向量：`|a| = sqrt(ax²+ay²+az²)`，静止时约等于 1g（16384 LSB，±2g 量程）。
- 检测：采用"动态基准 + 高/低阈值滞回"（施密特触发）：
  - 偏差超过 `SHAKE_HIGH_LSB`（默认 6000）→ 进入峰值状态；
  - 回落到 `SHAKE_LOW_LSB`（默认 2500）以下 → 计一步；
  - 两次计步间隔不小于 `MIN_INTERVAL_MS`（默认 280ms），防止一次晃动多次计数。
- 这是"晃动计数"级别的基础算法，不做步态识别。若想更灵敏/更迟钝，调整上述三个宏即可。

## 四、目录结构

```
SmartBand_MPU6050/
├── SmartBand_MPU6050.hex          # 已编译固件，可直接烧录
├── Libraries/                     # STM32F10x 标准外设库 V3.5 + CMSIS
│   ├── CMSIS/                     # 内核、启动文件 system_stm32f10x.c
│   └── SPL/                       # 标准外设驱动
└── Project/
    ├── User/                      # main.c、中断、配置
    │   └── main.c                 # 主程序：初始化 + 主循环 + LCD 界面
    ├── Driver/
    │   ├── myiic.c/.h             # 模拟 IIC（PB6=SCL, PB7=SDA）
    │   ├── mpu6050.c/.h           # MPU6050 驱动（读加速度/温度/角速度）
    │   ├── pedometer.c/.h         # 晃动计步算法
    │   ├── dht11.c/.h             # DHT11 温湿度（PE6）
    │   ├── lcd.c/.h               # ILI9341 FSMC 驱动 + 显示函数
    │   ├── font*.c/.h             # ASCII + 汉字点阵字库
    │   ├── touch.c/.h             # 电阻触摸（翻页）
    │   ├── systick.c/.h           # 延时与毫秒时基（纯软件，抗 ISP 跳转）
    │   └── usart.c/.h             # 串口（调试打印 115200）
    └── MDK-ARM/
        ├── SmartBand_MPU6050.uvproj   # Keil 工程（双击打开）
        └── SmartBand_MPU6050.uvopt
```

## 五、编译与烧录

1. 用 Keil MDK5 打开 `Project/MDK-ARM/SmartBand_MPU6050.uvproj`。
2. 点击 Rebuild（或 Build），编译器为 ARMCC V5.05，芯片 STM32F103VE。
3. 生成的固件在 `Project/MDK-ARM/Objects/SmartBand_MPU6050.hex`（工程根目录也放了一份）。
4. 通过 ISP 串口（BOOT0=1）或 J-Link/ST-Link 烧录。
   - 工程内已内置"ISP 跳转后自动软复位"逻辑，避免下载后屏幕异常，无需手动按复位。

## 六、串口调试

USART1（PA9=TX, PA10=RX），波特率 115200。启动后打印：

```
Smart band ready: ILI9341 + DHT11 + MPU6050(soft IIC PB6/PB7)
MPU6050 OK          # 或 NOT FOUND（检查接线/WHO_AM_I）
```

## 七、LCD 界面

- **主页（1/2）**：温度、湿度、步数（大字），右下角显示 MPU6050 状态和合向量。
- **详情页（2/2）**：三轴加速度 X/Y/Z 原始值 + 当前步数。
- 触摸屏幕切换两页；底部提示"晃动计步"。

## 八、常见问题

- **MPU 显示 NOT FOUND**：检查 PB6/PB7 接线、AD0 是否接地、模块供电 3.3V；用万用表确认 SDA/SCL 有上拉。
- **DHT11 显示 --.-**：DHT11 需外接在 PE6，注意 VCC/GND 与 DATA，读取间隔已设为 2s；首次上电需等待稳定。
- **LCD 白屏/黑屏**：确认 LCD 复位 PE1、背光 PD12 接线；本工程已处理 ISP 跳转软复位。
- **计步不灵**：调小 `SHAKE_HIGH_LSB`；**误计步**：调大 `SHAKE_HIGH_LSB` 或 `MIN_INTERVAL_MS`。
