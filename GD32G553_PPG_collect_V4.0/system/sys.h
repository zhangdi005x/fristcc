#ifndef __SYS_H__
#define __SYS_H__

#include "gd32g5x3.h"          // GD32 主头文件，包含 CMSIS 核心和寄存器定义
// 如果项目需要外设库函数，再按需包含，例如：
// #include "gd32g5x3_gpio.h"
// #include "gd32g5x3_i2c.h"
// ...

#define OS_SUPPORT 	0
#define SYS_CLK 		200   // GD32G553 主频最高 200MHz，根据实际配置

// 保留原有的类型定义（它们和 stdint.h 中的类型本质一致，但避免重复定义）
// 注意：gd32g5x3.h 已经包含了 stdint.h，提供了 uint32_t 等标准类型。
// 如果你的代码中大量使用 u32、s32 等，可以保留以下定义，但可能会与 stdint.h 中的宏冲突。
// 建议统一使用标准类型（uint32_t 等），或者使用 GD32 库中定义的类型（如 __IO 等）。
// 下面给出两种选择：

// 选项1：保留自定义类型（与标准类型名可能重复，但无冲突，因为只是 typedef）
typedef int32_t  s32;
typedef int16_t  s16;
typedef int8_t   s8;
typedef const int32_t sc32;  
typedef const int16_t sc16;  
typedef const int8_t sc8;  
typedef __IO int32_t  vs32;
typedef __IO int16_t  vs16;
typedef __IO int8_t   vs8;
typedef __I int32_t vsc32;  
typedef __I int16_t vsc16; 
typedef __I int8_t vsc8;   
typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;
typedef const uint32_t uc32;  
typedef const uint16_t uc16;  
typedef const uint8_t uc8; 
typedef __IO uint32_t  vu32;
typedef __IO uint16_t vu16;
typedef __IO uint8_t  vu8;
typedef __I uint32_t vuc32;  
typedef __I uint16_t vuc16; 
typedef __I uint8_t vuc8;

// 选项2：如果希望完全使用标准库类型，可以删除上述定义，但需要修改所有使用了 u32 等的代码。

#endif