# GD32CC 项目 Claude.md

本文件为 Claude Code 提供项目上下文和开发指导。

## 项目概述

这是一个基于 **GD32F303** 微控制器的生理信号采集系统，主要用于：
- **PPG 信号采集**：使用 MAX30102 传感器采集血氧和心率数据
- **ECG 信号采集**：使用 ADS1292 传感器采集心电数据
- **串口数据输出**：通过 UART 将采集数据传输至上位机

## 技术栈

- **微控制器**：GD32F303（ARM Cortex-M4，120MHz）
- **开发环境**：Keil MDK-ARM
- **固件库**：GD32F30x Standard Peripheral Library
- **调试工具**：J-Link
- **编程语言**：C语言

## 项目结构

```
GD32CC/
├── GD32CC/                      # 主程序目录
│   ├── main.c                   # 主程序（包含PPG+ECG联合采集）
│   ├── gd32f30x_it.c/h          # 中断处理
│   ├── systick.c/h              # 系统时钟配置
│   ├── gd32f30x_libopt.h        # 库配置选项
│   ├── bsp/                     # 板级支持包（外设驱动）
│   │   ├── ads1292/             # ECG传感器驱动（SPI接口）
│   │   │   ├── ads1292.c
│   │   │   └── ads1292.h
│   │   ├── max30102/            # PPG传感器驱动（I2C接口）
│   │   │   ├── max30102.c
│   │   │   └── max30102.h
│   │   ├── key/                 # 按键驱动
│   │   ├── led/                 # LED驱动
│   │   └── uart/                # 串口驱动
│   └── MDK-ARM/                 # Keil工程文件
│       └── GD32CC.uvprojx       # 工程配置文件
├── Library/                     # 固件库
│   └── Firmware/
│       ├── CMSIS/               # ARM核心文件
│       │   └── GD/GD32F30x/     # GD32设备支持
│       └── GD32F30x_standard_peripheral/  # GD32标准外设库
└── 工程迁移报告.md               # 工程配置说明
```

## 硬件接口定义

### MAX30102 (PPG传感器 - I2C接口)
- **SCL**: PB6
- **SDA**: PB7
- **INT**: PA1
- **I2C地址**: 0xAE(写) / 0xAF(读)

### ADS1292 (ECG传感器 - SPI接口)
- **SCK**: PA5
- **MISO**: PA6
- **MOSI**: PA7
- **CS**: PB5
- **PWDN**: PB0
- **START**: PB1
- **DRDY**: PB3

### UART (串口通信)
- **USART1**: PA2(TX) / PA3(RX)
- **波特率**: 默认配置（查看uart.c）

## 开发指南

### 编译配置
1. 打开 `GD32CC/MDK-ARM/GD32CC.uvprojx`
2. 验证 Include Paths 是否包含：
   - `..\..\Library\Firmware\CMSIS`
   - `..\..\Library\Firmware\CMSIS\GD\GD32F30x\Include`
   - `..\..\Library\Firmware\GD32F30x_standard_peripheral\Include`
   - `..\bsp\key`
   - `..\bsp\led`
   - `..\bsp\uart`
   - `..\bsp\max30102`
   - `..\bsp\ads1292`

### 代码结构说明
- **main.c** 包含多个测试版本（已注释）和最终的联合采集版本
- 当前激活的代码：PPG + ECG 联合采集模式
- 采集流程：
  - ECG: 每次 DRDY 信号触发采集（约500SPS，2ms/次）
  - PPG: 每5次 ECG 采集后读取一次（约100Hz）

### 数据格式
串口输出格式：
```
ECG: <ch1_data>,<ch2_data>
PPG: R=<red_value>,IR=<ir_value>
```

### 添加新传感器
1. 在 `bsp/` 目录创建新的驱动文件夹
2. 实现 `.c` 和 `.h` 文件
3. 在 `main.c` 中初始化和调用
4. 更新 Keil 工程的 Include Paths

## 常见问题

### 编译错误
- **#5: cannot open source input file**: 检查 Include Paths 配置
- **L6200E: Symbol main multiply defined**: 确保只有一个 main 函数未被注释

### 硬件连接问题
- **MAX30102 无响应**: 检查 I2C 连接，验证 PART_ID 应为 0x15
- **ADS1292 无响应**: 检查 SPI 连接，验证 ID 寄存器应为 0x72 或 0x73

### 调试建议
- 使用串口助手查看输出数据
- 先单独测试每个传感器，再进行联合采集
- 注意 DRDY 信号时序，避免数据丢失

## 相关资源

- GD32F303 数据手册
- MAX30102 数据手册
- ADS1292 数据手册
- GD32 标准外设库文档

## 注意事项

- DRDY 引脚 (PB3) 与 JTAG 接口复用，调试时需注意
- 系统默认使用 IRC8M 时钟，如需更高性能可配置 PLL
- 串口输出会影响采集实时性，生产环境建议优化输出频率
