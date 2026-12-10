#ifndef MIC_NETWORK_TRANSPORT_H /* 网关麦克风台架的 MQTT 网络传输接口。 */
#define MIC_NETWORK_TRANSPORT_H
#include <stdint.h>
#include <stddef.h>
int mic_network_configure(const uint8_t *packet, size_t length); /* 校验配置包并载入连接参数。 */
int mic_network_connect(void); /* 建立 MQTT 连接并订阅回复。 */
int mic_network_send(const uint8_t *packet, size_t length); /* 发布一个录音分片。 */
int mic_network_poll(void); /* 轮询 MQTT 连接以处理接收和保活。 */
void mic_network_close(void); /* 关闭网关网络连接。 */
uint32_t mic_network_epoch(void); /* 读取网关的纪元秒数。 */
void mic_network_reply(const uint8_t *packet, size_t length); /* 收到回复包后交由录音业务处理。 */
#endif
