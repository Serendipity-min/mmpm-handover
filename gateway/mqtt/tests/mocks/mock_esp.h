/* 网关 MQTT 主机测试的 ESP 替身接口，用于模拟应答、传输故障并观察路由。 */
#ifndef MOCK_ESP_H
#define MOCK_ESP_H
#include "gateway_transport.h"
#include "../../../storage/router.h"
#include <stddef.h>
#ifndef MOCK_USERNAME
/* 未另行指定时使用合成的测试身份。 */
#define MOCK_USERNAME "synthetic-user"
#define MOCK_CLIENT_ID "synthetic-client"
#endif
#ifndef MP_MQTT_GATEWAY_ID
#define MP_MQTT_GATEWAY_ID "GW-C-001"
#endif
/* 选择匹配、错号、缺失、半包、重复等确认场景。 */
enum { ACK_MATCH, ACK_WRONG, ACK_NONE, ACK_HALF, ACK_DUPLICATE, ACK_INBOUND, ACK_OLD, ACK_INBOUND_QOS1 };
/* 控制应答延迟及每次收发的字节上限。 */
extern int mock_ack_mode, mock_delay_ms, mock_read_limit, mock_send_limit;
extern int mock_send_error, mock_send_zero, mock_connack_code, mock_drop_ping;
extern int mock_drop_connack;
extern int mock_tls_started, mock_ping_count;
extern uint16_t mock_last_id, mock_old_id;
extern unsigned char mock_packet[2048];
extern size_t mock_packet_length;
extern const char *mock_fail_at;
extern MpRouter *mock_router_probe;
/* 重置模拟链路与观测状态。 */
void mock_reset(void);
/* 按数据流、采样率及回放标记构造测试帧。 */
MpFrame mock_frame(MpStream stream, uint16_t rate, bool replay);
/* 建立测试用 MQTT 连接。 */
void mock_connect(void);
/* 将指定字节排入模拟链路的接收队列。 */
void mock_queue(const unsigned char *packet, size_t length);
#endif
