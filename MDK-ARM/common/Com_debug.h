#ifndef __COM_DEBUG_H
#define __COM_DEBUG_H

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"

// 1. 设置一个日志打印开关  实际生产环境 日志输出比较占用CPU时间 建议全部关闭   开发调试的时候需要用到日志输出
// 2. 添加前缀  补全文件名称和行号  方便定位

#define DUBUG_ENABLE 1
#ifdef DUBUG_ENABLE

// 统一使用通用的宏去做日志输出
#define debug_printf(format, ...) printf("[%s:%d]" format "\r\n", __FILE__, __LINE__, ##__VA_ARGS__)

// 如果关闭日志打印开发
#else
#define debug_printf(...)

#endif // DUBUG_ENABLE

#endif // !__COM_DEBUG_H
