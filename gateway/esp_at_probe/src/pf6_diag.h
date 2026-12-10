#ifndef PF6_DIAG_H /* 网关 PF6 复位诊断的逐字节命令和应答行匹配器。 */
#define PF6_DIAG_H
#include <stdbool.h>
#include <stdint.h>

typedef struct { unsigned length; bool valid,used; } Pf6Command; /* 保存命令前缀长度、当前行有效性和是否已触发。 */
typedef struct { unsigned length; bool discard; } Pf6Reply; /* 保存应答匹配进度和本行丢弃标志。 */

static inline bool pf6_command_byte(Pf6Command *s,int byte){ /* 仅接受一次完整的 PF6 命令，允许 LF 或 CRLF 结尾。 */
    static const char command[]="PF6\r";
    if(s->used)return false;
    if(byte=='\n'){
        s->used=s->valid && (s->length==3u || s->length==4u);
        s->length=0;s->valid=true;
        return s->used;
    }
    if(s->length>=sizeof command-1 || byte!=command[s->length])s->valid=false;
    else s->length++;
    return false;
}

static inline bool pf6_reply_byte(Pf6Reply *s,int byte,const char *line,unsigned size){ /* 遇换行才确认整行匹配，读错或字节不符则丢弃本行。 */
    if(byte<0){s->discard=true;return false;}
    if(byte=='\n'){
        bool match=!s->discard && s->length==size-1u;
        *s=(Pf6Reply){0};
        return match;
    }
    if(s->length>=size-1u || byte!=line[s->length])s->discard=true;
    else s->length++;
    return false;
}
#endif
