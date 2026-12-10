/* 网关 ESP 复位主机测试：用模拟 GPIO 核验 PF6 开漏脉冲及 PC0 电平联锁。 */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { GPIO_Pin_0=1, GPIO_Pin_6=64, GPIO_Mode_IN=0, GPIO_Mode_OUT=1,
       GPIO_PuPd_UP=1, GPIO_OType_OD=1, RCC_AHB1Periph_GPIOC=4,
       RCC_AHB1Periph_GPIOF=32, ENABLE=1 };
typedef struct { unsigned GPIO_Pin,GPIO_Mode,GPIO_PuPd,GPIO_OType; } GPIO_InitTypeDef;
typedef struct { unsigned OTYPER; } TestGpio;
static TestGpio gpio_c,gpio_f;
#define GPIOC (&gpio_c)
#define GPIOF (&gpio_f)

static uint32_t g_uptime_ms,strap_drop_at,started,released_at;
static unsigned pulses,releases;
static bool pf6_high,strap_low_after_release;
static void RCC_AHB1PeriphClockCmd(unsigned pins,int on){
    assert(pins==(RCC_AHB1Periph_GPIOC|RCC_AHB1Periph_GPIOF) && on);
}
/* 检查 PC0 输入和 PF6 开漏输出的初始化条件。 */
static void GPIO_Init(TestGpio *port,GPIO_InitTypeDef *pin){
    assert(pin->GPIO_PuPd==GPIO_PuPd_UP);
    if(port==GPIOC)assert(pin->GPIO_Pin==GPIO_Pin_0 && pin->GPIO_Mode==GPIO_Mode_IN);
    else assert(port==GPIOF && pin->GPIO_Pin==GPIO_Pin_6 && pin->GPIO_Mode==GPIO_Mode_OUT &&
                pin->GPIO_OType==GPIO_OType_OD && gpio_f.OTYPER==GPIO_Pin_6 && pf6_high);
}
/* 按设定的时刻或释放事件模拟 PC0 拉低。 */
static int GPIO_ReadInputDataBit(TestGpio *port,unsigned pin){
    assert(port==GPIOC && pin==GPIO_Pin_0);
    return g_uptime_ms<strap_drop_at && !(strap_low_after_release && releases);
}
/* 记录复位脚释放的次数与时刻。 */
static void GPIO_SetBits(TestGpio *port,unsigned pin){
    assert(port==GPIOF && pin==GPIO_Pin_6 && gpio_f.OTYPER==GPIO_Pin_6);
    if(pulses){releases++;released_at=g_uptime_ms;}
    pf6_high=true;
}
/* 记录拉低 PF6 的时刻，以便核对低脉冲长度。 */
static void GPIO_ResetBits(TestGpio *port,unsigned pin){
    assert(port==GPIOF && pin==GPIO_Pin_6 && pf6_high);
    pulses++;started=g_uptime_ms;pf6_high=false;
}
static void platform_poll(void){g_uptime_ms++;}
#include "../src/esp_pf6_reset.inc"

/* PC0 初始为低时不发脉冲，为高时验证低脉冲持续 21 毫秒。 */
int main(void){
    strap_drop_at=0;
    assert(platform_esp_hard_reset()==0 && !pulses && !releases);
    strap_drop_at=UINT32_MAX;
    assert(platform_esp_hard_reset()==1 && pulses==1 && releases==1 && pf6_high &&
           released_at-started==21u);
    /* 脉冲期间或释放后 PC0 拉低时均返回失败，并保持 PF6 为低。 */
    pulses=releases=0;
    strap_drop_at=g_uptime_ms+5u;
    assert(platform_esp_hard_reset()==-1 && pulses==1 && !releases && !pf6_high);
    pulses=releases=0;strap_drop_at=UINT32_MAX;strap_low_after_release=true;
    assert(platform_esp_hard_reset()==-1 && pulses==2 && releases==1 && !pf6_high);
    puts("PASS_AN_PF6_OPEN_DRAIN_PULSE_AND_GPIO0_INTERLOCK");
}
