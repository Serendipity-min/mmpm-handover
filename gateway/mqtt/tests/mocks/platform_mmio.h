/* 网关 MQTT 平台主机测试桩，用内存变量模拟两路 USART 寄存器。 */
#ifndef PLATFORM_MMIO_H
#define PLATFORM_MMIO_H
#include <stdint.h>
/* 仅保留测试访问的状态、数据、分频和控制寄存器。 */
typedef struct { volatile uint32_t SR,DR,BRR,CR1; } TestUsart;
extern TestUsart platform_usart[2];
#define USART1 (&platform_usart[0])
#define USART3 (&platform_usart[1])
/* 模拟数据就绪、发送寄存器空及发送完成标志。 */
#define USART_SR_RXNE 0x20u
#define USART_SR_TXE 0x80u
#define USART_SR_TC 0x40u
#define USART_CR1_UE 0x2000u
/* 模拟接收溢出、噪声和帧错误标志。 */
#define USART_SR_ORE 8u
#define USART_SR_NE 4u
#define USART_SR_FE 2u
/* 中断屏蔽接口在主机上为空操作。 */
#define __disable_irq() ((void)0)
#define __enable_irq() ((void)0)
#define __get_PRIMASK() 0u
#define __set_PRIMASK(value) ((void)(value))
/* 供测试记录平台发送的单个字节。 */
void platform_test_tx(unsigned char byte);
#endif
