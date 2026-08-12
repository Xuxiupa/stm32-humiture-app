#include "App_freeRTOS.h"

// task1  参数是任意类型的指针
void task1(void *args);
TaskHandle_t task1_handle;

// task2
void task2(void *args);
TaskHandle_t task2_handle;
/**
 * @brief 启动FreeRTOS => 在main方法中调用  后面的代码不再生效
 *
 */
void App_freeRTOS_start(void)
{
    // 1. 创建任务
    // (1) taskFunction 任务函数
    // (2) 函数名称  没有实质性作用 就是看名字
    // (3) taskStackDepth 任务堆栈大小  单位是4字节
    // (4) 任务参数  任意类型  可以传递给任务函数  可以为空
    // (5) 任务优先级  数字越大 优先级越高   范围是 0-(configMAX_PRIORITIES-1)
    // (6) 任务句柄  用于控制任务  可以为空
    xTaskCreate(task1, "task1", 128, NULL, 1, &task1_handle);

    // 高优先级任务
    xTaskCreate(task2, "task2", 128, NULL, 2, &task2_handle);

    // 2. 启动freeRTOS调度器  // 系统会启动一个idle空闲任务
    vTaskStartScheduler();
}

// task1被调度之后执行的代码逻辑
void task1(void *args)
{

    // 强制要求 => freeRTOS中的task代码不能执行结束 => 末尾一定要是死循环
    while (1)
    {
        // debug_printf("task1 is runningtask1 is running");

        // 测试按键短按逻辑
        Key_type_value key_value = Inf_get_key_value();
        if (key_value != KEY_NONE)
        {
            debug_printf("key_value: %d", key_value);
        }

        // 延时1000ms  =>  延时函数是freeRTOS专用的
        // HAL_Delay(1000);  // 空转CPU  => 占用CPU资源
        // 低优先级任务可以使用不同的周期  释放可以时间短一下
        vTaskDelay(80); // 释放任务 => 将CPU资源给其他任务使用   执行空闲任务
    }
}

void task2(void *args)
{
    //初始化led
    Inf_led_start();

    while (1)
    {
        //点亮所有的led灯
       //Inf_led_write(0,0,0,0x06 + 0x3e80);
        
       //时钟显示
        // for(uint8_t i=0;i<24;i++)
        // {
        //     uint8_t shi = i/10;
        //     uint8_t ge = i%10;
        //     Inf_led_write(0,1,1,led_clk_h_s[shi] + led_clk_h_g[ge]);
        //     vTaskDelay(1000);
        // }

        //  //分钟显示
        // for(uint8_t i=0;i<60;i++)
        // {
        //     uint8_t shi = i/10;
        //     uint8_t ge = i%10;
        //     Inf_led_write(1,0,1,led_clk_m_s[shi] + led_clk_m_g[ge]);
        //     vTaskDelay(1000);
        // }

        //必须保持均匀的运行 =》 函数方法里面已经分配了LED亮的时间
        Inf_led_set_clock(16,30);

        //vTaskDelay(1000);
    }
}
