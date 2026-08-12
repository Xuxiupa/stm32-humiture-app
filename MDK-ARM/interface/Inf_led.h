#ifndef INF_LED_H
#define INF_LED_H       

#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"

#define LED_CLK_H HAL_GPIO_WritePin(LED_CLK_GPIO_Port,LED_CLK_Pin,GPIO_PIN_SET)
#define LED_CLK_L HAL_GPIO_WritePin(LED_CLK_GPIO_Port,LED_CLK_Pin,GPIO_PIN_RESET)   

#define LED_SDI_H HAL_GPIO_WritePin(LED_SDI_GPIO_Port,LED_SDI_Pin,GPIO_PIN_SET)
#define LED_SDI_L HAL_GPIO_WritePin(LED_SDI_GPIO_Port,LED_SDI_Pin,GPIO_PIN_RESET)   

//控制锁存数据引脚
#define LED_LE_H HAL_GPIO_WritePin(LED_LE_GPIO_Port,LED_LE_Pin,GPIO_PIN_SET)
#define LED_LE_L HAL_GPIO_WritePin(LED_LE_GPIO_Port,LED_LE_Pin,GPIO_PIN_RESET)      

//OEA 使能
#define LED_OEA_H HAL_GPIO_WritePin(LED_OEA_GPIO_Port,LED_OEA_Pin,GPIO_PIN_SET)
#define LED_OEA_L HAL_GPIO_WritePin(LED_OEA_GPIO_Port,LED_OEA_Pin,GPIO_PIN_RESET)          

//OEB 使能
#define LED_OEB_H HAL_GPIO_WritePin(LED_OEB_GPIO_Port,LED_OEB_Pin,GPIO_PIN_SET)
#define LED_OEB_L HAL_GPIO_WritePin(LED_OEB_GPIO_Port,LED_OEB_Pin,GPIO_PIN_RESET)          

//设计数组 保存时钟对应的数字
extern uint16_t led_clk_h_s[3];
extern uint16_t led_clk_h_g[10];

extern uint16_t led_clk_m_s[10];
extern uint16_t led_clk_m_g[10];
/**
 * @brief 控制总开关
 * 
 */
void Inf_led_start(void);

/**
 * @brief  关闭总开关
 * 
 */
void Inf_led_stop(void);

/**
 * @brief 写入数据
 * 
 * @param p00 VCCP00 电源控制
 * @param p01 VCCP01 电源控制
 * @param p02 VCCP02 电源控制
 * @param data 两个驱动芯片的数据
 */
void Inf_led_write(uint8_t p00,uint8_t p01,uint8_t p02,uint32_t data);

/**
 * @brief 设置时钟
 * 
 * @param h 小时
 * @param m 分钟
 */
void Inf_led_set_clock(uint8_t h,uint8_t m);

#endif
