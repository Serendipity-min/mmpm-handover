#ifndef MIC_PROTOCOL_H /* 网关麦克风的配置、录音分片与语音回复协议接口。 */
#define MIC_PROTOCOL_H
#include <stdint.h>
#include <stddef.h>
int mic_config_packet_valid(const uint8_t *p,size_t n); /* 检查 MCF3 配置包的长度、字段和 CRC。 */
int mic_config_byte(uint8_t packet[249],unsigned *position,uint8_t byte); /* 从起始字符 C 开始收集 249 字节配置包。 */
void mic_chunk_packet(uint8_t out[544],uint32_t session,unsigned seq,uint32_t whole_crc,const uint8_t data[512]); /* 为固定 64000 字节录音编码一片数据。 */
void mic_chunk_packet_length(uint8_t out[544],uint32_t session,unsigned seq,uint32_t whole_crc,const uint8_t *data,unsigned bytes); /* 按录音总字节数计算片数和末片的有效长度。 */
int mic_reply_packet_valid(const uint8_t *p,size_t n,uint32_t session,uint32_t whole_crc); /* 核对 MR01 回复与当前录音会话和整段 CRC 的对应关系。 */
#ifdef MP_FIVE_APPLIANCE
#define MIC_FACT_REPLY_HEADER 82u /* MR02 固定头长 82 字节，后接最多 120 字节正文。 */
#define MIC_FACT_REPLY_MAX (MIC_FACT_REPLY_HEADER+120u)
enum { MIC_REPLY_ADVICE=5, MIC_REPLY_CLARIFY, MIC_REPLY_NO_FACT }; /* 三种无需绑定具体测量值的回复状态。 */
typedef struct { /* 解析后的读数来源、有效期及指向原包正文的视图。 */
    uint64_t timestamp,expires;
    uint32_t seq,epoch,boot;
    uint8_t node,stream,status,synthetic;
    const uint8_t *text;unsigned length;
} MicFactReply;
int mic_fact_reply_valid(const uint8_t *p,size_t n,uint32_t session,uint32_t crc,uint64_t now,MicFactReply *out); /* 校验 MR02 的会话、来源和有效期，通过后填充回复结构。 */
#endif
#endif
