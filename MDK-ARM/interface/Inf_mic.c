#include "Inf_mic.h"
/**
 * @brief 根据MIC_IN的值判断是否有人说话
 * 
 * @return Mic_value 0 表示有人说话  1 表示没有人说话
 */
Mic_value Inf_get_mic_value(void)
{
    if(HAL_GPIO_ReadPin(MIC_IN_GPIO_Port,MIC_IN_Pin)==GPIO_PIN_RESET)
    {
        return MIC_ON;
    }
    return MIC_OFF;
}
