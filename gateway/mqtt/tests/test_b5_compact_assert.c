/* B5 网关 MQTT 紧凑断言主机测试：核验单次求值、致命标记和串口等待上限。 */
#include <assert.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MP_B5_EGRESS_FINAL 1
#define __arm__ 1
#include "../src/core_mqtt_config.h"

extern volatile uint32_t gateway_assert_latched;
static jmp_buf end;
static unsigned evaluated,polls,count,disabled,halted,unavailable;
static char text[64];
#define CHECK(condition) do{if(!(condition))exit(2);}while(0)
/* 模拟串口就绪查询，记录关中断后的轮询次数。 */
int gateway_assert_tx_ready(void){CHECK(disabled);polls++;return !unavailable;}
void gateway_assert_tx_write(unsigned char b){CHECK(disabled && count<63);text[count++]=(char)b;}
void gateway_assert_disable_interrupts(void){disabled=1;}
void gateway_assert_halt(void) __attribute__((noreturn));
/* 用非局部跳转截获停机，供测试检查致命状态。 */
void gateway_assert_halt(void){halted=1;longjmp(end,1);}
/* 条件通过和失败时都只求值一次，失败时锁存并输出固定标记。 */
int main(void){
    assert(++evaluated==1);CHECK(evaluated==1 && !halted);
    evaluated=0;
    if(!setjmp(end)){assert(++evaluated==0);return 3;}
    CHECK(evaluated==1 && halted && gateway_assert_latched && disabled);
    CHECK(!strcmp(text,"GW ASSERT_FATAL\r\n") && polls==count);
    /* 串口始终不可用时最多轮询 8192 次，随后停机。 */
    disabled=halted=count=polls=0;unavailable=1;
    if(!setjmp(end)){assert(0);return 4;}
    CHECK(halted && disabled && polls==8192 && !count);
    puts("COMPACT_ASSERT_CONDITION_ONCE_FATAL_MARKER_IRQ_AND_BOUNDED_UART_PASS");
    return 0;
}
