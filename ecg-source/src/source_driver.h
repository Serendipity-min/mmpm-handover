#ifndef MPM_SOURCE_DRIVER_H /* 心电信号源板的 DAC 输出控制、中断和诊断接口。 */
#define MPM_SOURCE_DRIVER_H
#include "source_waveform.h"
#define SRC_FAULT_CLOCK 1u /* 故障原因按位锁存，可同时记录多个原因。 */
#define SRC_FAULT_MODE 2u
#define SRC_FAULT_TABLE 4u
#define SRC_FAULT_DMA 8u
#define SRC_FAULT_UNDERRUN 16u
#define SRC_FAULT_DMA_STOP 32u
#define SRC_FAULT_EXCEPTION 64u
#define SRC_STATE_OFF 0u /* 输出状态区分关闭、静态、连续输出及故障后的静态或高阻。 */
#define SRC_STATE_STATIC 1u
#define SRC_STATE_STREAM 2u
#define SRC_STATE_FAULT_STATIC 3u
#define SRC_STATE_FAULT_HIGHZ 4u
typedef struct { /* 记录输出模式、时钟、传输计数和最近的 DMA/DAC 标志。 */
    uint32_t tag,version,mode,state,faults,mode_changes;
    uint32_t core_hz,timer_hz,psc,arr,table_length,completed_tables;
    uint32_t completed_dma_samples,bias_code,first_code,last_dma_flags,last_dac_flags;
    uint32_t dma_reset_count;
} SrcDiagnostic;
extern volatile SrcDiagnostic g_source_diag;
extern volatile uint32_t g_source_requested_mode;
extern uint32_t g_source_dma_buffer[SRC_MAX_TABLE];
void Src_Init(void); /* 初始化时钟和外设，默认关闭输出。 */
uint8_t Src_ApplyMode(uint32_t mode); /* 检查故障状态后应用指定的输出模式。 */
void Src_Fault(uint32_t reason); /* 锁存故障原因并停止波形输出。 */
void DMA1_Stream5_IRQHandler(void); /* 记录 DMA 错误或累计已传完的整表。 */
void TIM6_DAC_IRQHandler(void); /* 捕获并锁存 DAC 欠载故障。 */
#endif
