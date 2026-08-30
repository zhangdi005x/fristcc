# FreeRTOS 配置指南 - GD32G553 PPG 项目

## 1. 获取 FreeRTOS 内核源码

从 GitHub 下载 FreeRTOS 内核：
```bash
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git
```

或从官网下载：https://www.freertos.org/RTOS.html

## 2. 需要复制的文件

### 2.1 内核源文件（复制到 `middleware/FreeRTOS/`）
```
FreeRTOS-Kernel/
├── tasks.c
├── queue.c
├── list.c
├── timers.c
├── event_groups.c
└── stream_buffer.c (可选)
```

### 2.2 头文件（复制到 `middleware/FreeRTOS/include/`）
```
FreeRTOS-Kernel/include/
├── FreeRTOS.h
├── task.h
├── queue.h
├── semphr.h
├── timers.h
├── event_groups.h
├── portable.h
└── ... (所有 .h 文件)
```

### 2.3 移植层文件（复制到 `middleware/FreeRTOS/portable/Keil/ARM_CM33/`）
```
FreeRTOS-Kernel/portable/Keil/ARM_CM33/
├── port.c
└── portmacro.h
```

**注意：** GD32G553 是 Cortex-M33 无 TrustZone 模式，使用 `ARM_CM33` 移植。

### 2.4 内存管理（复制到 `middleware/FreeRTOS/portable/MemMang/`）
```
FreeRTOS-Kernel/portable/MemMang/
└── heap_4.c  (推荐：支持碎片合并)
```

## 3. 目录结构

完成后目录结构应为：
```
middleware/
└── FreeRTOS/
    ├── FreeRTOSConfig.h        # 已创建
    ├── FreeRTOS_Setup_Guide.md # 本文件
    ├── include/                 # FreeRTOS 头文件
    │   ├── FreeRTOS.h
    │   ├── task.h
    │   ├── queue.h
    │   └── ...
    ├── portable/
    │   ├── Keil/
    │   │   └── ARM_CM33/
    │   │       ├── port.c
    │   │       └── portmacro.h
    │   └── MemMang/
    │       └── heap_4.c
    ├── tasks.c
    ├── queue.c
    ├── list.c
    ├── timers.c
    └── event_groups.c
```

## 4. Keil 工程配置

已在 `GD32G553_PPG_V1.0.uvprojx` 中添加包含路径：
```
.\middleware\FreeRTOS\include
.\middleware\FreeRTOS\portable\Keil\ARM_CM33
```

### 4.1 添加源文件到 Keil 工程

在 Keil 中添加新的 Group "FreeRTOS"，包含以下文件：
- `middleware/FreeRTOS/tasks.c`
- `middleware/FreeRTOS/queue.c`
- `middleware/FreeRTOS/list.c`
- `middleware/FreeRTOS/timers.c`
- `middleware/FreeRTOS/event_groups.c`
- `middleware/FreeRTOS/portable/Keil/ARM_CM33/port.c`
- `middleware/FreeRTOS/portable/MemMang/heap_4.c`

## 5. 配置说明

`FreeRTOSConfig.h` 已针对 GD32G553 配置：

| 配置项 | 值 | 说明 |
|--------|-----|------|
| configCPU_CLOCK_HZ | 64MHz | 系统时钟 |
| configTICK_RATE_HZ | 1000 | 1ms tick |
| configMAX_PRIORITIES | 5 | 5级优先级 |
| configTOTAL_HEAP_SIZE | 48KB | 堆空间 |
| configENABLE_FPU | 1 | 启用 FPU |
| configENABLE_TRUSTZONE | 0 | NTZ 模式 |

### 5.1 中断优先级配置

| 配置项 | 值 | 说明 |
|--------|-----|------|
| configLIBRARY_LOWEST_INTERRUPT_PRIORITY | 15 | 最低优先级 |
| configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY | 5 | FreeRTOS API 可用的最高优先级 |

**重要：** 所有使用 FreeRTOS API 的中断优先级必须 >= 5

## 6. 注意事项

1. **SysTick 冲突**：FreeRTOS 会接管 SysTick_Handler，原项目的 delay.c 使用 DWT 不受影响

2. **SVC/PendSV**：FreeRTOS 会提供这两个异常的处理函数，需移除原 gd32g5x3_it.c 中的实现

3. **堆栈大小**：每个任务需要独立堆栈，建议根据任务复杂度分配：
   - PPG 采集任务：256 words (1KB)
   - BLE 通信任务：256 words (1KB)
   - LCD 显示任务：256 words (1KB)

4. **内存使用**：
   - Flash：约 30-50KB (FreeRTOS 内核)
   - SRAM：约 50-60KB (堆 + 任务栈)
   - 总计需约 100KB Flash + 80KB SRAM
