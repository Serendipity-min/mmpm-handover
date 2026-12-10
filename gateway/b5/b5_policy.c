#include "b5_policy.h" /* B5 网关的 MQTT 发布身份检查和帧时效策略。 */
#include <string.h>
int b5_identity_allowed(const char *client, const char *user) { /* 客户端标识和用户名都须与 B5 配置匹配。 */
    return !strcmp(client, B5_CLIENT_ID) && !strcmp(user, B5_USERNAME);
}
int b5_prepare_publish(MpFrame *f, uint64_t now) { /* 设置合成标记并校验源时间，决定丢弃、实时发送或标记为回放。 */
#ifdef MP_FORMAL_CLOUD
    f->synthetic = f->stream >= MP_NODE_STATUS;
#else
    f->synthetic = true;
#endif
    if (f->timestamp > now + 1000u || !f->timestamp) return 0;
    if (now > f->timestamp && now - f->timestamp > 5000u) { /* 超过 5 秒的状态帧丢弃，其余旧帧标记为回放。 */
        if (f->stream == MP_GATEWAY_STATUS || f->stream == MP_NODE_STATUS) return 0;
        f->replay = true;
    }
    return 1;
}
