# STM32 温湿度闹钟项目

基于 STM32F103 + FreeRTOS 的桌面温湿度闹钟，集成环境采集、RTC 时钟、LED 显示、音频提示与按键/触摸/声控交互。

## 硬件环境
- MCU：STM32F103C8T6
- 温湿度传感器：DHT11
- 实时时钟：DS1302
- LED 驱动：TC5020EJ 灯板
- 音频芯片：NV020D
- 调试器：ST-Link

## 软件特性
- STM32CubeMX 生成工程，HAL 库开发
- FreeRTOS 多任务调度：采集、显示、按键、闹钟、音频
- 修正 PendSV 中断映射，保证任务切换正常
- DHT11 单总线采集增加临界区保护，避免时序被打断
- 状态机管理：正常显示 / 时间设置 / 闹钟设置
- NV020D 音频播放使用独立高优先级任务，防止时序错乱

## 遇到的问题与解决
- PendSV_Handler 与 xPortPendSVHandler 映射写反 → 修正后系统稳定
- DHT11 位接收循环变量用错 → 修正后数据稳定
- 采集过程被任务调度打断 → 增加临界区保护
- 音频播放时序被干扰 → 独立高优先级任务处理

## 编译与烧录
- 开发环境：Keil MDK-ARM
- 打开工程：`MDK-ARM/Humiture.uvprojx`
- 下载方式：ST-Link 烧录
- 工程结构：
  - `Core/`：应用层代码
  - `Drivers/`：HAL 库与 CMSIS
  - `MDK-ARM/`：Keil 工程文件

## 仓库地址
- GitHub：https://github.com/Xuxiupa/stm32-humiture-app
- Gitee：https://gitee.com/yin-yongchu103/stm32-humiture-app