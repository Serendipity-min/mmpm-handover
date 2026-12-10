#ifndef FIVE_FIELD01_WINDOW_H /* B5 网关 FIELD01 现场采集的时间预算和录音长度。 */
#define FIVE_FIELD01_WINDOW_H
#include <stdint.h>
#define FIELD01_READY_MS 45000u /* 启动后接受命令的就绪窗口。 */
#define FIELD01_PRE_MS 60000u /* 预检命令的执行预算。 */
#define FIELD01_WINDOW_MS 150000u /* 从 T0 起计算的业务窗口。 */
#define FIELD01_HARD_MS 210000u /* 自启动起算的绝对截止时间。 */
#define FIELD01_AUDIO_AT_MS 35000u /* T0 后第 35 至 40 秒为音频触发窗口。 */
#define FIELD01_AUDIO_END_MS 40000u
#define FIELD01_AUDIO_CHUNKS 64u
#define FIELD01_MIN_SAMPLES ((FIELD01_AUDIO_CHUNKS-1u)*256u+1u) /* 每片容纳 256 点，前 63 片满后再加一点即需第 64 片。 */
#define FIELD01_PCM_SAMPLES (FIELD01_MIN_SAMPLES+31u)

static inline uint32_t field01_remaining(uint32_t now,uint32_t t0) { /* T0 前按就绪窗口、T0 后按业务窗口计算剩余毫秒，并受绝对截止时间约束。 */
    uint32_t end=t0?t0+FIELD01_WINDOW_MS:FIELD01_READY_MS;
    if(end>FIELD01_HARD_MS)end=FIELD01_HARD_MS;
    return now<end?end-now:0;
}
#endif
