#include "Inf_led.h"

//设计数组 保存时钟对应的数字
uint16_t led_clk_h_s[3] = {0x0000,0x0006,0x005b};
uint16_t led_clk_h_g[10] = {0x1f80,0x0300,0x2d80,0x2780,0x3300,0x3680,0x3e80,0x0380,0x3f80,0x3780};

uint16_t led_clk_m_s[10] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
uint16_t led_clk_m_g[10] = {0x1f80,0x0300,0x2d80,0x2780,0x3300,0x3680,0x3e80,0x0380,0x3f80,0x3780};

/**
 * @brief 控制总开关
 *  P04为低  打开，VCC_DIRVER接3.3v
 */
void Inf_led_start(void)
{
    HAL_GPIO_WritePin(P04_GPIO_Port,P04_Pin,GPIO_PIN_RESET);
}

/**
 * @brief  关闭总开关
 * 
 */
void Inf_led_stop(void)
{
    HAL_GPIO_WritePin(P04_GPIO_Port,P04_Pin,GPIO_PIN_SET);
}

/**
 * @brief 写入数据
 * 
 * @param p00 VCCP00 电源控制
 * @param p01 VCCP01 电源控制
 * @param p02 VCCP02 电源控制
 * @param data 两个驱动芯片的数据
 */
void Inf_led_write(uint8_t p00,uint8_t p01,uint8_t p02,uint32_t data)
{
    //先写入电源控制
    HAL_GPIO_WritePin(VCCP00_GPIO_Port,VCCP00_Pin,(GPIO_PinState)p00);
    HAL_GPIO_WritePin(VCCP01_GPIO_Port,VCCP01_Pin,(GPIO_PinState)p01);
    HAL_GPIO_WritePin(VCCP02_GPIO_Port,VCCP02_Pin,(GPIO_PinState)p02);
    
    //传输数据高位在前  先发的是最后一个芯片 right
    for(uint8_t i=0;i<32;i++)
    {
        if(data & (0x80000000 >> i))
        { 
            LED_SDI_H;
        }
        else
        {
            LED_SDI_L;
        }

        LED_CLK_L;
        LED_CLK_H;
    }

    //锁存数据
    LED_LE_H;
    LED_LE_L;
    
    //OE 使能 低电平有效
    LED_OEA_L;
    LED_OEB_L;

}

/**
 * @brief 设置时钟
 * 
 * @param h 小时
 * @param m 分钟
 */
void Inf_led_set_clock(uint8_t h,uint8_t m)
{
    //先让h亮5ms
    uint8_t h_shi = h%10;
    uint8_t h_ge = h%10;
    Inf_led_write(0,1,1,led_clk_h_s[h_shi] + led_clk_h_g[h_ge]);
    vTaskDelay(5);
    
    //再让m亮5ms
    uint8_t m_shi = m/10;
    uint8_t m_ge = m%10;
    Inf_led_write(1,0,1,led_clk_m_s[m_shi] + led_clk_m_g[m_ge]);
    vTaskDelay(5);

}





