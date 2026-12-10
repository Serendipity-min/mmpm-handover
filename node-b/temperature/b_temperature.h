#ifndef B_TEMPERATURE_H /* B 板温度采集接口，通过 UART4 接收 GY641 的物体温度。 */
#define B_TEMPERATURE_H
#include "gy641.h"
typedef struct { /* 汇总串口接收和溢出计数、串口错误及模块解析状态。 */
    uint32_t received, overflow, uart_errors;
    Gy641 module;
} BTempDiag;
extern BTempDiag g_b_temp;
void BTemp_Init(void); /* 配置 UART4 接收通道、中断和接收队列。 */
void BTemp_Task(uint32_t now); /* 从接收队列取出带时间戳的字节交给帧解析器。 */
int BTemp_Get(uint32_t now, uint16_t *centi); /* 读取仍在有效期内的物体温度，以百分之一摄氏度计。 */
#endif
