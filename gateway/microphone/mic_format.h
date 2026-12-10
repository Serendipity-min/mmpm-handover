#ifndef MP_MIC_FORMAT_H /* 网关麦克风的采样格式、PCM 转换和 CRC 接口。 */
#define MP_MIC_FORMAT_H
#include <stdint.h>
#define MIC_RATE 16000u /* 每秒 16000 帧，每个采集块为 160 帧（10 毫秒）。 */
#define MIC_BLOCK_FRAMES 160u
#define MIC_BLOCK_WORDS (MIC_BLOCK_FRAMES * 4u) /* 一帧占四个 16 位字。 */
#define MIC_SAMPLES (MIC_RATE * 2u) /* 按两秒录音计算样本容量。 */
int32_t mic_sample24(uint16_t high, uint16_t low); /* 由两个半字还原带符号的 24 位样本。 */
int16_t mic_pcm16(uint16_t high, uint16_t low); /* 保留样本的高 16 位作为 PCM 值。 */
uint32_t mic_crc32(const void *data, unsigned bytes); /* 计算完整缓冲区的 CRC-32。 */
uint32_t mic_crc32_update(uint32_t crc, const void *data, unsigned bytes); /* 在已有中间状态上继续计算下一段的 CRC。 */
#endif
