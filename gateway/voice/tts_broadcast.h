#ifndef MPM_TTS_BROADCAST_H /* 网关语音模块通过 MQTT 接收广播并交给 TTS 队列。 */
#define MPM_TTS_BROADCAST_H

#include "tts_queue.h"

#define TTS_BROADCAST_TOPIC "mpm/v1/GW-C-001/voice/broadcast" /* 网关监听的语音广播主题。 */

void tts_broadcast_init(TtsIo io); /* 绑定播报端口并清空广播队列。 */
bool tts_broadcast_offer(const uint8_t *frame, size_t length, uint64_t utc_ms); /* 校验帧格式和签发时间，将有效广播加入队列。 */
void tts_broadcast_poll(uint32_t now); /* 处理串口状态回码，在播放器就绪时提交未过期的广播。 */
void tts_broadcast_stop(uint32_t now); /* 清空待播队列，并取消正在发送或播放的语音。 */

#endif
