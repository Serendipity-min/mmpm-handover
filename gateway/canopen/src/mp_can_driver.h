#ifndef MP_CAN_DRIVER_H /* 网关 CANopen 驱动适配接口，负责端口绑定、帧分发和发送队列。 */
#define MP_CAN_DRIVER_H
#include "301/CO_driver.h"

typedef struct /* 将端口编号、使能标志与 CANopenNode 模块实例关联。 */
{
    unsigned id;
    bool enabled;
    CO_CANmodule_t *module;
} MpCanPort;

void mp_bus_poll(void); /* 轮询底层并尝试发送队首待发帧。 */
void mp_bus_receive(MpCanFrame *frame); /* 按注册的标识符和掩码向接收槽分发帧。 */
int mp_bus_transmit(MpCanFrame *frame); /* 发送一帧；硬件实现可替换主机内存总线的默认实现。 */
void mp_bus_reset(void); /* 清空端口绑定、队列及计数，恢复在线状态。 */
void mp_bus_set_online(bool online); /* 切换总线在线状态，离线时丢弃队列并计数。 */
uint32_t mp_bus_frames(void); /* 读取已从待发队列成功发送的帧数。 */
uint32_t mp_bus_dropped(void); /* 读取总线累计丢弃的帧数。 */
#endif
