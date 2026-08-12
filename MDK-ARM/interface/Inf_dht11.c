#include "Inf_dht11.h"

// 用户存储每次读取到的值
uint8_t data[5] = {0};

/**
 * @brief DHT11模块上电之后需要延时1s才能使用
 *
 */
void Inf_dht11_init(void)
{
    // 健壮性冗余 确保在上电延时之前DHT11是高电平
    DHT11_DATA_H;
    // 上电需要延时1S =>使用2s延时
    vTaskDelay(2000); // 使用freeRTOS的延时必须在启动freeRTOS之后才能使用
}

/**
 * @brief 获取DHT11的温湿度数据 只保留整数部分即可  温度要确定正负
 *
 * @param temperature
 * @param humidity
 */
void Inf_dht11_get_data(int8_t *temperature, int8_t *humidity)
{
    int8_t temp = 0;
    int8_t hum = 0;

    // 1.发送起始信号 => 拉低引脚18-30ms  =》标准值20ms
    DHT11_DATA_L;
    vTaskDelay(20);
    DHT11_DATA_H;

    // 2.接收回复的响应信号 =》回复信号的高低电平时间有没有具体意义？ =》没有 唯一的使用意义就是可以释放CPU到点了再回来看这个引脚（时间不足1ms  释放CPU也没意义）
    // 如果DHT11模块坏了 不能正确返回响应信号 =》 写超时的逻辑  超时的时间大概是2s
    uint32_t count_max = 0xffffff;
    while (DHT11_DATA_Read == GPIO_PIN_SET && count_max--)
    {
        // 等待响应信号拉低
    }
    while (DHT11_DATA_Read == GPIO_PIN_RESET && count_max--)
    {
        // 发送低电平的响应信号  会持续83us
        //  等待响应信号拉高
    }
    while (DHT11_DATA_Read == GPIO_PIN_SET && count_max--)
    {
        // 发送高电平的响应信号  会持续87us
        //  等待响应信号拉低
    }
    // 3.判断是超时了  还是接收到正确的响应信号
    if (count_max == 0)
    {
        debug_printf("DHT11 响应超时");
        return;
    }
    // 4.接收数据 数据格式 5个字节 高位在前
    //  使用双重循环 =》 写一遍代码 表示循环5次
    for (uint8_t i = 0; i < 5; i++)
    {
        data[i] = 0;
        for (uint8_t j = 0; j < 8; j++)
        {
            // 等待拉高电平读取数据
            while (DHT11_DATA_Read == GPIO_PIN_RESET)
            {
            }
            // 延时27-68us  选择使用40us
            Inf_Delay_us(40);
            if (DHT11_DATA_Read == GPIO_PIN_SET)
            {
                // 如果读到高电平 =》 表示读取数据为1
                data[i] |= (1 << (7 - j));
                // 等待下降沿 =》 进入下一轮读数
                while (DHT11_DATA_Read == GPIO_PIN_SET)
                {
                    // 等待拉低 =》进入下一轮读数 ，因为1的延时时间是68us要大于40us
                }
            }
            else
            {
                // 如果读到低电平 =》 表示是数据0
                // 不用写data[i] &= ~(1<<(7-i));  =》因为data[i]已经是0了  所以不用写了
                // 本身已经是下降沿了 =》直接等待下一轮的上升沿即可 不需要操作
            }
        }
    }
    // 5.校验数据 湿度整数 湿度小数  温度整数 温度小数
    uint32_t sum = data[0] + data[1] + data[2] + data[3];
    if ((uint8_t)sum == data[4])
    {
        // 校验通过 =>可以赋值
        hum = data[0];
        // 赋值温度的整数部分
        temp = data[2];
        // 判断正负
        if (data[3] & 0x80)
        {
            // 温度是负数
            temp = -temp;
        }
        // 赋值返回
        *humidity = hum;
        *temperature = temp;
    }
    else
    {
        // 没有通过校验
        debug_printf("DHT11 数据校验失败");
    }
}
