#ifndef MP_MIC_API_H /* 网关麦克风的采集控制、PCM 数据和运行诊断接口。 */
#define MP_MIC_API_H
#include <stdint.h>
int mic_initialize(void); /* 初始化采集外设并报告是否成功。 */
void mic_record_begin(void); /* 开始一段新的录音。 */
void mic_record_poll(void); /* 处理已到达的采集块并检查结束或故障条件。 */
void mic_record_cancel(void); /* 中止采集并记录取消状态。 */
#ifdef MP_FIVE_APPLIANCE
void mic_record_finish(void); /* 结束当前采集，保留已录样本。 */
#endif
unsigned mic_record_state(void); /* 查询录音进行、完成或异常等状态。 */
const int16_t *mic_record_pcm(unsigned *count); /* 返回 PCM 缓冲区并给出已录样本数。 */
void mic_record_export(void); /* 导出采集诊断信息和 PCM 字节。 */
typedef struct { uint32_t frames, blocks, dma_errors, overruns, decode_cycles_max; } MicDiag; /* 累计帧数、块数、DMA 错误、溢出和最长解码周期数。 */
void mic_diagnostics(MicDiag *); /* 读取当前采集诊断快照。 */
#endif
