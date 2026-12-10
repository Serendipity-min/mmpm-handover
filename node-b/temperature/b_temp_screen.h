#ifndef B_TEMP_SCREEN_H /* B 板独立温度屏的初始化、刷新和输出选择接口。 */
#define B_TEMP_SCREEN_H
#include <stdint.h>
void BTempScreen_Init(void); /* 初始化屏幕串口与主页控件。 */
void BTempScreen_Refresh(uint32_t now); /* 以当前时间检查物体温度，刷新数值和有效性提示。 */
int BTempScreen_IsSelected(void); /* 查询当前 HMI 输出是否指向温度屏。 */
#endif
