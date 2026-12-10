#ifndef AI_SERIAL_CONSOLE_MAIN_H /* 网关 ESP-AT 探针的系统节拍中断声明。 */
#define AI_SERIAL_CONSOLE_MAIN_H

#include "stm32f4xx.h"

void SysTick_Handler(void); /* 每次 SysTick 中断累计一毫秒运行时间。 */

#endif
