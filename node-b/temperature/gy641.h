#ifndef B_GY641_H /* B 板 GY641 温度模块的串口帧解析和物体温度读取接口。 */
#define B_GY641_H
#include <stdint.h>
#define GY641_FRAME_BYTES 12u /* 每个完整的 GY641 数据帧占 12 字节。 */
typedef struct { /* 保存收帧进度、错误计数、最近一帧及三路温度值。 */
    uint32_t frames, checksum_errors, header_errors, last_ms;
    uint16_t object_centi, ambient_centi, body_centi;
    uint8_t emissivity, used, present, frame[GY641_FRAME_BYTES], last_frame[GY641_FRAME_BYTES];
} Gy641;
void gy641_init(Gy641 *s); /* 清空解析状态与历史帧。 */
int gy641_feed(Gy641 *s, uint8_t byte, uint32_t now); /* 逐字节组帧，收到完整有效帧时更新读数与时间。 */
int gy641_object(const Gy641 *s, uint32_t now, uint16_t *centi); /* 检查读数有效性和时效，返回百分之一摄氏度的物体温度。 */
#endif
