#include "Inf_nv020d.h"

/**
 * @brief 初始化延时 要求延时500ms
 *
 */
void Inf_nv020d_init(void)
{
    Inf_Delay_us(500);
}

/**
 * @brief 写入一个字节
 *
 * @param data
 */
void Inf_nv020d_send_byte(uint8_t data)
{
    // 1.初始化过程
    NV020D_CLK_H;

    //提前设置好D1的值
    if (data & (1))
    {
        NV020D_DATA_H;
    }
    else
    {
        NV020D_DATA_L;
    }
    // 2.发送起始命令
    NV020D_CLK_L;
    vTaskDelay(5);
    // 循环发送指令
    for (uint8_t i = 0; i < 8; i++)
    {
        if (data & (1 << i))
        {
            NV020D_DATA_H;
        }
        else
        {
            NV020D_DATA_L;
        }
        NV020D_CLK_L;
        Inf_Delay_us(400);
        NV020D_CLK_H;
        Inf_Delay_us(400);
    }
    NV020D_DATA_H;
}

// /**
//  * @brief 写入一个指令
//  *
//  * @param cmd
//  */
// void Inf_nv020d_send_cmd(uint8_t cmd)
// {
//     // 等待忙状态
//     while (NV020D_BUSY_READ == GPIO_PIN_RESET)
//     {
//         //间隔性释放CPU资源
//         vTaskDelay(10);
//     }
//     // 两个指令之间最小间隔是100ms
//     vTaskDelay(100);

//     Inf_nv020d_send_byte(0xf1);
//     // 0-0xdf(0-223) 表示播放对应下标位置的语音
//     Inf_nv020d_send_byte(cmd);
//     Inf_nv020d_send_byte(0xf3);
//     uint8_t sum = (uint8_t)(0xf1 + cmd + 0xf3);
//     Inf_nv020d_send_byte(sum);
// }


//测试出来单线控制比双线更稳定，以及发送0-223命令播放音频，发送不存在的指令（比如0xFE）会停止播放
/**
 * @brief 写入一个指令
 *
 * @param cmd
 */
void Inf_nv020d_send_cmd(uint8_t cmd)
{
    //使用单线控制
    //初始化
    NV020D_CTR_H;

    //1.拉低控制线4-6ms
    NV020D_CTR_L;
    vTaskDelay(4);

    //2.发送数据
    for(uint8_t i=0; i<7;i++)
    {
        if(cmd & (1 << i))
        {
            //发送1   3:1
            NV020D_CTR_H;
            Inf_Delay_us(1200);
            NV020D_CTR_L;
            Inf_Delay_us(400);
        }
        else
        {
            //发送0   1:3
            NV020D_CTR_H;
            Inf_Delay_us(400);
            NV020D_CTR_L;
            Inf_Delay_us(1200);
        }
    }
    //拉高控制线
    NV020D_CTR_H;
    //两个指令之间间隔100ms
    vTaskDelay(100);

}

/**
 * @brief 设置音量 0-7
 * 
 * @param volume  音量等级
 */
void Inf_nv020d_set_volume(uint8_t volume)
{
    if(volume >7)
    {
        debug_printf("音量超出范围");
        volume = 7;
    }

    Inf_nv020d_send_cmd(0xE0 + volume);
}

/**
 * @brief  发送一个空指令 = 》停止播放
 * 
 */
void Inf_nv020d_stop(void)
{
    //可以添加一个判断 当前是否在播放 busy线 拉低的情况

    //也可以不判断  直接发送停止 0xFE是芯片手册不存在的命令，会导致停止播放
    Inf_nv020d_send_cmd(0xFE);
}

