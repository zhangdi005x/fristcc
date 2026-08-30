# GD32G553 PPG Collect V4.0 - 工程调试指南

## 项目概述

这是一个基于 **GD32G553CE** (ARM Cortex-M33, 64MHz) 的 **PPG 光电容积脉搏波信号采集与健康监测系统**。

**核心功能：**
- 双路 TI AFE4404 模拟前端采集 PPG 信号 (100Hz 采样率)
- 通过 USART1 将原始数据发送到外部模块 (BLE) 进行处理
- 接收外部模块返回的健康参数 (心率、血氧、血压)
- SPI LCD 显示健康数据

**工程文件：** `GD32G553_PPG_V1.0.uvprojx` (Keil MDK)

---

## FreeRTOS 任务架构

### 任务划分

| 任务名称 | 优先级 | 栈大小 | 功能 |
|---------|--------|--------|------|
| **PPG 采集任务** | 3 (最高) | 256 words (1KB) | 100Hz 读取双路 AFE4404 数据并发送 |
| **BLE 通信任务** | 2 | 256 words (1KB) | 处理 USART1 接收的健康参数 |
| **LCD 显示任务** | 1 (最低) | 256 words (1KB) | 增量刷新 LCD 显示 |
| **Idle 任务** | 0 | 128 words | FreeRTOS 默认空闲任务 |

### 任务间通信

| 通信对象 | 类型 | 用途 |
|---------|------|------|
| `xQueueHealthData` | Queue (4个元素) | BLE 任务 → LCD 任务传递健康数据 |
| `xTaskPPG` | Task Notification | TIMER2 中断 → PPG 任务触发采集 |

### 任务调度流程

```
TIMER2 中断 (100Hz)
    │
    ▼
vTaskNotifyGiveFromISR(xTaskPPG)
    │
    ▼
┌─────────────────────────────────────┐
│ vTaskPPG采集 (优先级3)               │
│ - 读取 AFE4404 #1, #2 数据          │
│ - USART1 发送原始 PPG 数据          │
└─────────────────────────────────────┘
    │
    ▼
┌─────────────────────────────────────┐
│ vTaskBLE通信 (优先级2)               │
│ - 接收 USART1 数据                   │
│ - 解析 "心率,血氧,收缩压,舒张压"     │
│ - 发送到 xQueueHealthData            │
└─────────────────────────────────────┘
    │
    ▼
┌─────────────────────────────────────┐
│ vTaskLCD显示 (优先级1)               │
│ - 接收 xQueueHealthData 数据         │
│ - 增量刷新 LCD 显示                  │
└─────────────────────────────────────┘
```

---

## 目录结构

```
GD32G553_PPG_collect_V4.0/
├── src/                          # 应用源文件
│   ├── main.c                    # 主程序 + FreeRTOS 任务
│   ├── gd32g5x3_init.c           # 外设初始化
│   └── gd32g5x3_it.c             # 中断处理
├── inc/                          # 应用头文件
│   ├── gd32g5x3_init.h           # 引脚定义 + 初始化声明
│   ├── gd32g5x3_it.h             # 中断声明
│   └── gd32g5x3_libopt.h         # 库选项
├── HARDWARE/                     # 硬件驱动
│   ├── AFE4404/                  # AFE4404 PPG 传感器驱动
│   ├── IIC/                      # 软件 I2C 驱动
│   └── LCD/                      # SPI LCD 驱动 (ST7735S)
├── middleware/                   # 中间件
│   └── FreeRTOS/                 # FreeRTOS 内核
│       ├── FreeRTOSConfig.h      # FreeRTOS 配置文件
│       ├── include/              # FreeRTOS 头文件
│       ├── portable/             # 移植层
│       │   ├── Keil/ARM_CM33/    # Keil MDK 移植
│       │   └── MemMang/          # 内存管理 (heap_4.c)
│       ├── tasks.c               # 任务管理
│       ├── queue.c               # 队列
│       ├── list.c                # 链表
│       ├── timers.c              # 软件定时器
│       └── event_groups.c        # 事件组
├── firmware/                     # GD32 标准库
├── system/                       # 系统工具 (DWT 延时)
└── CLAUDE.md                     # 本文档
```

---

## 硬件引脚映射

### AFE4404 #1 (PPG 传感器 1)
| 信号 | GPIO | 引脚 |
|------|------|------|
| I2C SCL | GPIOB | PIN_5 |
| I2C SDA | GPIOB | PIN_6 |
| RESET | GPIOB | PIN_3 |
| DRDY | GPIOB | PIN_4 |

### AFE4404 #2 (PPG 传感器 2)
| 信号 | GPIO | 引脚 |
|------|------|------|
| I2C SCL | GPIOB | PIN_1 |
| I2C SDA | GPIOB | PIN_2 |
| RESET | GPIOC | PIN_4 |
| DRDY | GPIOB | PIN_0 |

### LCD (软件 SPI)
| 信号 | GPIO | 引脚 |
|------|------|------|
| SCK | GPIOC | PIN_6 |
| MOSI | GPIOB | PIN_15 |
| RES | GPIOB | PIN_13 |
| DC | GPIOB | PIN_14 |
| CS | GPIOA | PIN_8 |
| BLK | GPIOB | PIN_12 |

### 串口
| 串口 | TX | RX | 波特率 | 用途 |
|------|----|----|--------|------|
| USART0 | PA9 | PA10 | 115200 | 调试输出 |
| USART1 | PA2 | PA3 | 115200 | BLE 模块通信 |

### 其他
| 信号 | GPIO | 引脚 | 功能 |
|------|------|------|------|
| WORK_STATUS LED | GPIOB | PIN_7 | 状态指示灯 |

---

## 中断优先级配置

| 中断 | 优先级 | 功能 | FreeRTOS 兼容 |
|------|--------|------|---------------|
| TIMER2 | (5, 0) | 100Hz 采样触发 | 是 (= 5) |
| USART1 | (5, 1) | BLE 数据接收 | 是 (= 5) |
| SysTick | 15 (最低) | FreeRTOS tick | FreeRTOS 管理 |
| PendSV | 15 (最低) | 上下文切换 | FreeRTOS 管理 |

**FreeRTOS 配置：**
- `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY = 5`
- 优先级 >= 5 的中断可以调用 FreeRTOS API
- 优先级 < 5 的中断不能调用 FreeRTOS API，但响应更快
- **重要：** TIMER2 中断调用了 `vTaskNotifyGiveFromISR()`，必须设置为 5

---

## 系统时钟

- **时钟源：** IRC8M (内部 8MHz)
- **PLL 配置：** 8MHz × 16 / 2 = **64 MHz**
- **AHB/APB1/APB2/APB3：** 全部 1:1
- **SysTick：** 由 FreeRTOS 管理 (1ms tick)

---

## 数据流

```
AFE4404 #1 (I2C: PB5/PB6)
    ↓
GD32G553 MCU ──→ USART1 TX (PA2) ──→ 外部 BLE 模块
    ↑                                      ↓
    └──── USART1 RX (PA3) ←── "HR,SpO2,HBP,LBP\r\n"
    ↓
LCD 显示 (心率、血氧、血压)
```

**上传数据格式：** `"led3_val_1,led3_val_2\r\n"` (100Hz)
**接收数据格式：** `"hr,spo2,high_bp,low_bp\r\n"` (如 "84,0,113,70")

---

## 关键函数

### main.c
- `vTaskPPG采集()` - PPG 数据采集任务 (优先级3)
- `vTaskBLE通信()` - BLE 通信任务 (优先级2)
- `vTaskLCD显示()` - LCD 显示任务 (优先级1)
- `USART1_IRQHandler()` - USART1 接收中断
- `LCD_ShowValue16()` - 高效数字显示函数

### gd32g5x3_init.c
- `msd_clock_init()` - 时钟配置 (64MHz)
- `msd_gpio_init()` - GPIO 初始化
- `msd_timer2_init()` - TIMER2 配置 (100Hz)
- `msd_usart0_init()` / `msd_usart1_init()` - 串口初始化

### gd32g5x3_it.c
- `TIMER2_IRQHandler()` - 使用 FreeRTOS 任务通知唤醒 PPG 任务
- 其他中断处理函数

### AFE4404.c
- `afe4404_init(n)` - 初始化 AFE4404 芯片
- `afe4404_get_sample_data()` - 读取 LED1/LED2/LED3 采样值
- `afe4404_set_led3_curr(val, n)` - 设置 LED3 电流

---

## FreeRTOS 配置说明

### FreeRTOSConfig.h 关键配置

| 配置项 | 值 | 说明 |
|--------|-----|------|
| configCPU_CLOCK_HZ | 64MHz | 系统时钟 |
| configTICK_RATE_HZ | 1000 | 1ms tick |
| configMAX_PRIORITIES | 5 | 5级优先级 |
| configMINIMAL_STACK_SIZE | 128 words | 最小栈大小 |
| configTOTAL_HEAP_SIZE | 48KB | 堆空间 |
| configENABLE_FPU | 1 | 启用 FPU |
| configENABLE_TRUSTZONE | 0 | NTZ 模式 |
| configCHECK_FOR_STACK_OVERFLOW | 2 | 栈溢出检测 |

### 内存使用

- **Flash：** 约 80-100KB (应用 + FreeRTOS)
- **SRAM：** 约 60-70KB (堆 + 任务栈)
  - FreeRTOS 堆：48KB
  - PPG 任务栈：1KB
  - BLE 任务栈：1KB
  - LCD 任务栈：1KB
  - 主栈：1KB

---

## 调试要点

### 1. 串口调试
- 使用 USART0 (PA9/PA10) 查看 `printf` 输出
- 波特率 115200, 8N1

### 2. FreeRTOS 调试
- **栈溢出：** 检查 `vApplicationStackOverflowHook` 是否被调用
- **堆空间不足：** 检查 `vApplicationMallocFailedHook` 是否被调用
- **任务状态：** 使用 `uxTaskGetStackHighWaterMark()` 检查栈使用情况

### 3. 常见问题排查
- **AFE4404 无数据：** 检查 I2C 通信、复位引脚、DRDY 引脚
- **LCD 不显示：** 检查 SPI 引脚、背光 (BLK 低电平有效)
- **USART1 无数据：** 检查 BLE 模块连接、波特率匹配
- **采样率不稳：** 检查 TIMER2 配置、任务优先级

### 4. 关键变量监控
- `afe1_ppg.led_val[2]` - AFE4404 #1 LED3 值
- `afe2_ppg.led_val[2]` - AFE4404 #2 LED3 值
- `hr_val`, `spo2_val`, `high_bp_val`, `low_bp_val` - 显示的健康参数

### 5. AFE4404 配置参数
- I2C 地址：0x58 (8-bit) / 0x2C (7-bit)
- PRF：200Hz
- LED 电流范围：0-100mA
- TIA 反馈电阻：10KΩ
- TIA 反馈电容：2.5pF
- Ambient DAC：47µA

---

## 注意事项

1. **FreeRTOS 任务通知：** TIMER2 中断使用 `vTaskNotifyGiveFromISR()` 唤醒 PPG 任务，比信号量更高效

2. **中断优先级：** USART1 优先级为 5，兼容 FreeRTOS API 调用；TIMER2 优先级为 4，也兼容

3. **LCD 增量刷新：** 为避免阻塞高优先级任务，LCD 分多个周期更新

4. **无 DMA：** 所有通信均使用轮询/中断方式

5. **delay.c 的 DWT 延时：** 在 FreeRTOS 中会阻塞调度器，短延时可用，长延时应使用 `vTaskDelay()`

---

## 快速调试命令

```bash
# 编译工程 (在 Keil 中)
# Project -> Build Target (F7)

# 下载调试 (在 Keil 中)
# Flash -> Download (F8)

# 串口调试
# 使用串口工具连接 USART0 (PA9/PA10) 查看调试信息
```

---

## FreeRTOS 移植指南

详细的 FreeRTOS 移植步骤请参考：
`middleware/FreeRTOS/FreeRTOS_Setup_Guide.md`

### 快速步骤

1. 下载 FreeRTOS 内核源码
2. 复制源文件到 `middleware/FreeRTOS/`
3. 在 Keil 工程中添加 FreeRTOS 组
4. 编译并测试

---

## 后续调试建议

1. **验证 FreeRTOS 启动：** 检查任务是否正常创建和调度
2. **验证 AFE4404 通信：** 读取芯片 ID 寄存器确认 I2C 正常
3. **检查采样数据：** 通过 USART0 打印 LED 值，确认数据有效
4. **测试 BLE 通信：** 发送测试数据到 USART1，验证双向通信
5. **LCD 显示测试：** 固定显示测试数值，排除显示问题
6. **集成测试：** 完整流程验证 (采集 → 发送 → 接收 → 显示)
