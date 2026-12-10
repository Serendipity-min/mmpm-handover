#ifndef B5_PASS_RECOVERY_H /* B5 网关 ESP 透传恢复：限制重入和复位，保存跨软复位的恢复记录。 */
#define B5_PASS_RECOVERY_H
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { PASS_REENTRY_MAX=3, PASS_STABLE_MS=300000 }; /* 最多重入三次，连续在线五分钟后可清除恢复状态。 */
#define PASS_RESUME_TAG UINT32_C(0x50414c00)

typedef struct { uint32_t tag, inverse; } PassResume; /* 标签与按位取反值配对，用于校验复位前保存的记录。 */
typedef struct { unsigned reentries; bool reset_used; } PassRecovery; /* 记录本轮恢复的重入次数以及是否已用过复位。 */
#ifdef MP_LINK_RESILIENCE
typedef struct { uint32_t consecutive,total; } PassLinkDrops; /* 分别累计连续断链数和总断链数。 */
static inline uint32_t pass_link_drop(PassLinkDrops *drops){ /* 登记断链并给出重试延迟，第五次起为 30 秒。 */
    drops->consecutive++;drops->total++;
    return drops->consecutive<5u?2000u<<(drops->consecutive-1u):30000u;
}
#endif
typedef struct { /* 汇总启动阶段复位、转义、AT 确认与串口错误基线。 */
    uint32_t reset_flags,next_at,uart_err0;
    unsigned escape_sent,at_ok,resumed,reentries;
    bool done;
} PassBootDiag;

static inline uint32_t pass_acquire_backoff(uint32_t *next){ /* 返回本次等待值，并更新下次获取链路的退避时间。 */
    uint32_t delay=*next;
    *next=delay<15000u?delay*2u:30000u;
    return delay;
}

static inline bool pass_boot_diag_due(PassBootDiag *diag,uint32_t now){ /* 首分钟内按 5 秒边界安排启动诊断。 */
    if(diag->done)return false;
    if(now>=60000u){diag->done=true;return false;}
    if(now<diag->next_at)return false;
    diag->next_at=(now/5000u+1u)*5000u;
    return true;
}

static inline void pass_boot_diag_append(char *out,size_t size,const PassBootDiag *diag){ /* 在诊断窗口内追加启动字段，结束后只写行尾。 */
    if(diag->done){(void)snprintf(out,size,"\r\n");return;}
    (void)snprintf(out,size," boot_rst=%lx boot_escape=%u boot_at=%u boot_resume=%u boot_reentries=%u boot_uart_err0=%lu\r\n",
        (unsigned long)diag->reset_flags,diag->escape_sent,diag->at_ok,diag->resumed,diag->reentries,
        (unsigned long)diag->uart_err0);
}

static inline bool pass_resume_take(PassRecovery *state,volatile PassResume *record,bool software_reset){ /* 取出并清空记录，软复位时校验标签并恢复重入次数。 */
    uint32_t tag=record->tag,inverse=record->inverse;
    record->tag=0;record->inverse=0;
    if(!software_reset)return true;
    unsigned count=tag&0xffu;
    if((tag&~UINT32_C(0xff))!=PASS_RESUME_TAG || inverse!=~tag || !count || count>PASS_REENTRY_MAX)
        return false;
    *state=(PassRecovery){count,true};
    return true;
}

static inline bool pass_reset_allowed(const PassRecovery *state,bool stopped,bool timed){ /* 仅在未停止、未触发限时且仍有恢复额度时允许复位。 */
    return !stopped && !timed && !state->reset_used && state->reentries<PASS_REENTRY_MAX;
}

static inline bool pass_session_limit(unsigned *reentries){ /* 已用重入次数达到上限减一时，置满计数并报告会话受限。 */
    if(*reentries<PASS_REENTRY_MAX-1u)return false;
    *reentries=PASS_REENTRY_MAX;
    return true;
}

static inline void pass_resume_save(const PassRecovery *state,volatile PassResume *record){ /* 把下一次重入次数编码进标签，连同反码保存。 */
    uint32_t tag=PASS_RESUME_TAG|(state->reentries+1u);
    record->inverse=~tag;
    record->tag=tag;
}

static inline bool pass_recovery_stable(PassRecovery *state,uint32_t now,uint32_t online_since){ /* 在线时长达到稳定期后清零恢复状态。 */
    if(!state->reentries || now-online_since<PASS_STABLE_MS)return false;
    *state=(PassRecovery){0};
    return true;
}
#endif
