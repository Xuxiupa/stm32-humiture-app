#include"Inf_touch.h"

/**
 * @brief 获取触摸按键的值
 * 
 * @return Touch_value 0 表示没有被触摸  1 表示被触摸
 */
Touch_value Inf_get_touch_value(void)
{
    if(HAL_GPIO_ReadPin(TOUCH_GPIO_Port,TOUCH_Pin)==GPIO_PIN_RESET)
    {
        return TOUCH_NONE;
    }
    return TOUCH_UP;
}

