#include <breakpadeasy/crash_handler.h>
#include <iostream>
#include <thread>
#include <chrono>

void trigger_crash() {
    volatile int* p = nullptr;
    *p = 1;
}

int main() {
    std::cout << "启动崩溃测试程序..." << std::endl;

    // 初始化崩溃处理器
    BreakpadEasy::CrashHandler crash_handler("/tmp/breakpadeasy_dumps");

    // 添加一些自定义信息
    crash_handler.SetCustomInfo("version", "1.0.0");
    crash_handler.SetCustomInfo("process_type", "example");

    std::cout << "崩溃处理器已初始化" << std::endl;
    std::cout << "崩溃转储将保存到: /tmp/breakpadeasy_dumps" << std::endl;
    
    std::cout << "3秒后触发崩溃..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    trigger_crash();
    
    return 0;
} 