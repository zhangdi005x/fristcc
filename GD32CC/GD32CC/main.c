//// 一 串口调试代码
//#include "gd32f30x.h"
//#include "systick.h"
//#include "uart.h"
//#include <stdio.h>

////void led_init(void);    // 如果不需要 LED 可删除相关代码


//int main(void)
//{
//    /* 配置系统滴答定时器（用于延时） */
//    systick_config();

//    /* 初始化 USART1 (PA2/PA3) */
//    uart1_init();

//    /* 如果需要使用 printf 重定向，请保留 fputc */

//    while (1) {
//        uart1_send_string((uint8_t *)"123\r\n");
//        delay_1ms(500);  // 每 500ms 发送一次
////        printf("System Start\r\n");

//    }
//}


///* 重定向 printf 到 USART1 */
//int fputc(int ch, FILE *f)
//{
//    usart_data_transmit(USART1, (uint8_t)ch);
//    while (RESET == usart_flag_get(USART1, USART_FLAG_TBE));
//    return ch;
//}


//// 二 ppg调试代码
//#include "gd32f30x.h"
//#include "systick.h"
//#include "uart.h"
//#include "max30102.h"
//#include <stdio.h>
//#include <string.h>

///* 辅助函数：将整数转为字符串（简单实现） */
//void itoa_simple(uint32_t num, char *buf) {
//    int i = 0;
//    if (num == 0) {
//        buf[i++] = '0';
//        buf[i] = '\0';
//        return;
//    }
//    while (num > 0) {
//        buf[i++] = (num % 10) + '0';
//        num /= 10;
//    }
//    buf[i] = '\0';
//    // 反转字符串
//    for (int j = 0; j < i / 2; j++) {
//        char t = buf[j];
//        buf[j] = buf[i - 1 - j];
//        buf[i - 1 - j] = t;
//    }
//}

///* 发送一个整数到串口 */
//void uart_send_num(uint32_t num) {
//    char str[12];
//    itoa_simple(num, str);
//    uart1_send_string((uint8_t*)str);
//}

//int main(void)
//{
//    uint8_t id;
//    uint32_t red, ir;
//    char msg[50];
//    
//    /* 1. 初始化系统滴答和串口 */
//    systick_config();
//    uart1_init();
//    
//    /* 等待串口稳定 */
//    delay_1ms(200);
//    
//    /* 发送启动信息 */
//    uart1_send_string((uint8_t*)"\r\n=== MAX30102 Test Start ===\r\n");
//    
//    /* 2. 读取并显示 PART_ID，验证 I2C 通信 */
//    uart1_send_string((uint8_t*)"Init GPIO and I2C...\r\n");
//    MAX30102_GPIO_Init();
//    MAX30102_I2C_Init();
//    
//    uart1_send_string((uint8_t*)"Read PART_ID...\r\n");
//    id = MAX30102_GetPartID();
//    uart1_send_string((uint8_t*)"PART_ID = 0x");
//    if (id < 0x10) uart1_send_byte('0');
//    uart_send_num(id);
//    uart1_send_string((uint8_t*)" (expected 0x15)\r\n");
//    
//    if (id != 0x15) {
//        uart1_send_string((uint8_t*)"Error: MAX30102 not responding. Check wiring.\r\n");
//        while(1);
//    }
//    
//    /* 3. 完整初始化 MAX30102 */
//    uart1_send_string((uint8_t*)"Full initialization...\r\n");
//    MAX30102_Init();
//    uart1_send_string((uint8_t*)"Init done. LED should be glowing.\r\n");
//    
//    /* 4. 清空 FIFO 中可能存在的旧数据 */
//    uart1_send_string((uint8_t*)"Clearing FIFO...\r\n");
//    for (int i = 0; i < 32; i++) {
//        MAX30102_ReadFIFO(&red, &ir);
//    }
//    
//    /* 5. 主循环：读取并打印 PPG 原始数据 */
//    uart1_send_string((uint8_t*)"Start reading PPG data...\r\n");
//    while (1) {
//        // 不使用 INT 等待，直接延时读取（100Hz 采样，每10ms一个样本）
//        delay_1ms(20);  // 每20ms读取一次，足够FIFO积累2个样本
//        
//        MAX30102_ReadFIFO(&red, &ir);
//        
//        // 打印格式：R=xxxxx, IR=xxxxx
//        uart1_send_string((uint8_t*)"R=");
//        uart_send_num(red);
//        uart1_send_string((uint8_t*)", IR=");
//        uart_send_num(ir);
//        uart1_send_string((uint8_t*)"\r\n");
//    }
//}

//// 三  ECG调试代码

//#include "gd32f30x.h"
//#include "uart.h"
//#include "ads1292.h"

///* ----------------------------------------------------------------
// * 简易忙等延时，用于上电前稳定（不依赖任何外设）
// * ---------------------------------------------------------------- */
//static void startup_delay(volatile uint32_t n)
//{
//    while (n--) { __NOP(); }
//}

//int main(void)
//{
//    /* ① 系统时钟先确认稳定（GD32F303 上电后默认 IRC8M 运行）
//     *    如果你有 system_clock_120m_init()，在这里调用
//     *    如果工程用了 SystemInit() + startup 文件，这里可省略  */
//    startup_delay(100000u);     /* 等待电源和晶振稳定 */

//    /* ② 串口初始化（必须在时钟配置之后！） */
//    uart1_init();
//    uart1_send_string((uint8_t*)"\r\n===== ADS1292 ECG =====\r\n");

//    /* ③ ADS1292 初始化 */
//    ecg_init();

//    uart1_send_string((uint8_t*)"[LOOP] Waiting DRDY...\r\n");

//    while (1)
//    {
//        /* DRDY 低电平 = 新数据就绪（RDATAC 模式下约 2ms 一次@500SPS） */
//        if (DRDY_RD() == 0)
//        {
//            ecg_read_data((uint8_t *)ads_buf);

//            int32_t c1 = ecg_ch1((uint8_t *)ads_buf);
//            int32_t c2 = ecg_ch2((uint8_t *)ads_buf);

//            uart1_send_string((uint8_t *)"CH1=");
//            uart_s32(c1);
//            uart1_send_string((uint8_t *)",CH2=");
//            uart_s32(c2);
//            uart1_send_string((uint8_t *)"\r\n");

//            /* 等 DRDY 恢复高，避免同一帧被重复读 */
//            while (DRDY_RD() == 0);
//        }
//    }
//}

// 三  总体调试代码
#include "gd32f30x.h"
#include "systick.h"
#include "uart.h"
#include "max30102.h"
#include "ads1292.h"
#include <stdio.h>

/* 整数转字符串 */
void itoa_simple(uint32_t num, char *buf) {
    int i = 0;
    if (num == 0) { buf[i++] = '0'; buf[i] = '\0'; return; }
    while (num) { buf[i++] = (num % 10) + '0'; num /= 10; }
    buf[i] = '\0';
    for (int j = 0; j < i / 2; j++) {
        char t = buf[j]; buf[j] = buf[i-1-j]; buf[i-1-j] = t;
    }
}
void uart_send_num(uint32_t num) {
    char str[12]; itoa_simple(num, str); uart1_send_string((uint8_t*)str);
}
void uart_send_s32(int32_t num) {
    if (num < 0) { uart1_send_byte('-'); num = -num; }
    uart_send_num((uint32_t)num);
}

int main(void) {
    uint32_t red, ir;
    int32_t ecg1, ecg2;
    uint8_t ecg_cnt = 0;                // ECG 采样计数

    /* 1. 系统初始化 */
    systick_config();
    uart1_init();
    delay_1ms(200);

    uart1_send_string((uint8_t*)"\r\n====== PPG + ECG Combined ======\r\n");

    /* 2. 初始化 MAX30102 (PPG) */
    MAX30102_GPIO_Init();
    MAX30102_I2C_Init();
    uint8_t pid = MAX30102_GetPartID();
    uart1_send_string((uint8_t*)"PPG ID: 0x");
    if (pid < 0x10) uart1_send_byte('0');
    uart_send_num(pid);
    uart1_send_string((uint8_t*)"\r\n");
    if (pid != 0x15) {
        uart1_send_string((uint8_t*)"MAX30102 init fail!\r\n");
        while(1);
    }
    MAX30102_Init();
    // 清空 FIFO
    for (int i = 0; i < 32; i++) MAX30102_ReadFIFO(&red, &ir);

    /* 3. 初始化 ADS1292 (ECG) */
    ecg_init();
    uint8_t eid = ecg_read_reg(0x00);
    uart1_send_string((uint8_t*)"ECG ID: 0x");
    uart_send_num(eid);
    uart1_send_string((uint8_t*)"\r\n");
    uart1_send_string((uint8_t*)"Start streaming...\r\n");

    /* 4. 主循环 */
    while (1) {
        /* ----- ECG 采集（每次 DRDY 低有效） ----- */
        if (DRDY_RD() == 0) {
            ecg_read_data((uint8_t*)ads_buf);
            ecg1 = ecg_ch1((uint8_t*)ads_buf);
            ecg2 = ecg_ch2((uint8_t*)ads_buf);

            uart1_send_string((uint8_t*)"ECG: ");
            uart_send_s32(ecg1);
            uart1_send_byte(',');
            uart_send_s32(ecg2);
            uart1_send_string((uint8_t*)"\r\n");

//            /* 每 10 次 ECG 数据（≈20ms）采集一次 PPG */50HZ
//            if (++ecg_cnt >= 10) {
            /* 每 5 次 ECG（≈10ms）采集一次 PPG → 100 Hz */
                if (++ecg_cnt >= 5) {
                ecg_cnt = 0;
                MAX30102_ReadFIFO(&red, &ir);
                uart1_send_string((uint8_t*)"PPG: R=");
                uart_send_num(red);
                uart1_send_string((uint8_t*)",IR=");
                uart_send_num(ir);
                uart1_send_string((uint8_t*)"\r\n");
            }

            /* 等待 DRDY 恢复高，避免重复读取 */
            while (DRDY_RD() == 0);
        }
    }
}
