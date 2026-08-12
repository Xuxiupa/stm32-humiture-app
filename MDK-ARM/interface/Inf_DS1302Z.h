#ifndef _INF_DS1302Z_H_
#define _INF_DS1302Z_H_ 

#include "gpio.h"

// DS1302 寄存器地址
#define DS1302_SECOND_REG 0x80
#define DS1302_MINUTE_REG 0x82
#define DS1302_HOUR_REG 0x84
#define DS1302_DAY_REG 0x86
#define DS1302_MONTH_REG 0x88
#define DS1302_WEEK_REG 0x8A
#define DS1302_YEAR_REG 0x8C

// DS1302 控制寄存器
#define DS1302_CONTROL_REG 0x8E

// DS1302 读写模式
#define DS1302_WRITE_MODE 0x00
#define DS1302_READ_MODE 0x01

//控制引脚
#define DS_CLK_H HAL_GPIO_WritePin(DS_CLK_GPIO_Port,DS_CLK_Pin,GPIO_PIN_SET)
#define DS_CLK_L HAL_GPIO_WritePin(DS_CLK_GPIO_Port,DS_CLK_Pin,GPIO_PIN_RESET)

#define DS_IO_H HAL_GPIO_WritePin(DS_IO_GPIO_Port,DS_IO_Pin,GPIO_PIN_SET)
#define DS_IO_L HAL_GPIO_WritePin(DS_IO_GPIO_Port,DS_IO_Pin,GPIO_PIN_RESET)

#define DS_RST_H HAL_GPIO_WritePin(DS_RST_GPIO_Port,DS_RST_Pin,GPIO_PIN_SET)
#define DS_RST_L HAL_GPIO_WritePin(DS_RST_GPIO_Port,DS_RST_Pin,GPIO_PIN_RESET)

//读取DS_IO引脚的值
#define DS_IO_READ HAL_GPIO_ReadPin(DS_IO_GPIO_Port,DS_IO_Pin)

/**
 * @brief DS1302Z的延时函数,延时3s之后的误差大概在0.3s左右
 * 
 * @param us 
 */
void Inf_Delay_us(uint32_t us);

/**
 * @brief 读取DS1302Z的某个寄存器的值
 * 
 * @param reg_addr 
 * @return uint8_t 
 */
uint8_t Inf_DS1302Z_Read_Byte(uint8_t reg_addr);

/**
 * @brief 写入DS1302Z的某个寄存器的值
 * 
 * @param reg_addr 
 * @param data 
 */
void Inf_DS1302Z_Write_Byte(uint8_t reg_addr, uint8_t data);



#endif // _INF_DS1302Z_H_
