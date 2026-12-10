#ifndef MPM_SOURCE_WAVEFORM_H /* 心电信号源板的 DAC 波形表及定时参数接口。 */
#define MPM_SOURCE_WAVEFORM_H
#include <stdint.h>
#define SRC_SAMPLE_HZ 1000u /* 每秒向 DAC 输出的采样点数。 */
#define SRC_BIAS_CODE 2048u /* 静态偏置码；下列上下限用于校验整张波形表。 */
#define SRC_MIN_CODE 1024u
#define SRC_MAX_CODE 3328u
#define SRC_MAX_TABLE 2000u /* DMA 缓冲可容纳的最大点数。 */
typedef enum { SRC_OFF=0, SRC_BIAS=1, SRC_SINE_1HZ=2, SRC_ECG_60=3, SRC_ECG_90=4 } SrcMode; /* 选择关闭、静态偏置、1 Hz 正弦或两种标称心率的心电波形。 */
typedef struct { /* 描述采样码表、点数、每表心搏数和标称心率。 */
    const uint16_t *codes;
    uint32_t length, beats_per_table, nominal_bpm;
} SrcTable;
const SrcTable *Src_GetTable(uint32_t mode); /* 按模式取表，未知模式返回空指针。 */
uint8_t Src_CopyRotated(const uint16_t *codes,uint32_t length,uint32_t *out); /* 校验后从第 1 点循环复制，衔接 DAC 预装的第 0 点。 */
uint8_t Src_TimerPlan(uint32_t timer_hz,uint32_t *psc,uint32_t *arr); /* 按目标采样率计算定时器预分频和自动重装值。 */
#endif
