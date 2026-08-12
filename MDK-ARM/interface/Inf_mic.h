#ifndef INF_MIC_H
#define INF_MIC_H

#include "gpio.h"
typedef enum
{
    MIC_ON,
    MIC_OFF
} Mic_value;
/**
 * @brief 根据MIC_IN的值判断是否有人说话
 * 
 * @return Mic_value 0: 有人说话  1: 没有人说话
 */
Mic_value Inf_get_mic_value(void);

#endif // INF_MIC_H 
