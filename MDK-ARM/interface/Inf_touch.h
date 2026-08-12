#ifndef __INF_TOUCH_H__
#define __INF_TOUCH_H__

#include "gpio.h"


typedef enum
{
    TOUCH_NONE = 0, // 没有触摸
    TOUCH_UP,   //被触摸
    
} Touch_value;
/**
 * @brief 获取当前触摸开关的值
 * 
 * @return Touch_value  0 没有触摸  1 被触摸
 */
Touch_value Inf_get_touch_value(void);

#endif // __INF_TOUCH_H__
