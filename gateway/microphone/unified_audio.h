#ifndef MP_UNIFIED_AUDIO_H /* 网关统一音频接口，串联录音、分片上传、云端回复与本地播报。 */
#define MP_UNIFIED_AUDIO_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define UA_TURN_BUDGET_MS 300000u /* 一次录音至播报流程的总时限为五分钟。 */
enum { UA_DISABLED, UA_IDLE, UA_RECORDING, UA_HASHING, UA_UPLOADING, UA_WAITING, /* 描述一轮音频任务的阶段及停止、失败状态。 */
       UA_PLAYING, UA_STOPPING, UA_FAILED };
extern unsigned final_can_mask;
#ifdef MP_AUDIO_DISABLED /* 关闭音频功能的构建使用以下空操作和固定状态。 */
static inline void unified_audio_init(void) {}
static inline void unified_audio_local_poll(void) {}
static inline void unified_audio_step(bool idle) {(void)idle;}
static inline void unified_audio_network(bool connected) {(void)connected;}
static inline void unified_audio_command(int byte,bool allowed) {(void)byte;(void)allowed;}
static inline void unified_audio_stop(void) {}
static inline bool unified_audio_quiet(void) {return true;}
static inline bool unified_audio_send_due(void) {return false;}
static inline int gateway_audio_ready(void) {return 1;}
static inline void unified_audio_report(void) {}
#else
void unified_audio_init(void); /* 初始化麦克风和播报队列。 */
void unified_audio_local_poll(void); /* 轮询采集与播报状态，检查故障和超时。 */
void unified_audio_step(bool telemetry_idle); /* 分步计算录音 CRC，在遥测空闲时推进分片发送。 */
void unified_audio_network(bool connected); /* 更新联网状态，活动会话遇到断线时停止。 */
void unified_audio_command(int byte, bool export_allowed); /* 处理本地录音、停止、状态及受限导出命令。 */
#ifdef MP_FIVE_APPLIANCE
void unified_audio_key(bool pressed); /* 消抖后按录音状态响应按键。 */
bool unified_audio_fact_current(unsigned node,unsigned stream,uint32_t seq,uint32_t epoch,uint32_t boot); /* 检查回复引用的序号与启动标识是否仍对应当前读数。 */
#endif
void unified_audio_reply(const uint8_t *, size_t); /* 校验收到的回复并向 TTS 提交播报文本。 */
void unified_audio_stop(void); /* 取消录音或播报并进入停止流程。 */
bool unified_audio_quiet(void); /* 返回当前是否处于录音阶段之外。 */
bool unified_audio_send_due(void); /* 判断下一片是否已达到发送间隔且无在途音频片。 */
void unified_audio_report(void); /* 有待报告的状态变化时输出音频诊断。 */
int gateway_audio_subscribe(void); /* 订阅音频回复主题。 */
int gateway_audio_ready(void); /* 检查网络和回复订阅是否就绪。 */
int gateway_audio_begin(const uint8_t packet[544]); /* 发起一个 544 字节音频包的 QoS 1 发布。 */
int gateway_audio_result(void); /* 读取最近一次音频发布结果。 */
int gateway_audio_pending(void); /* 查询是否有等待确认的音频发布。 */
#endif
int gateway_audio_configure(const uint8_t *, size_t); /* 从配置包载入本次连接使用的易失参数。 */
#endif
