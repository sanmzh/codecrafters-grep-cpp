// 在 Server2.cpp 中添加这些宏定义
#include <iostream>
// 基本调试输出宏，包含文件名和行号
#define DEBUG_LOG(msg) \
    std::cerr << "[DEBUG] " << __FILE__ << ":" << __LINE__ << " - " << msg << std::endl

// 条件调试输出，只在满足条件时输出
#define DEBUG_LOG_IF(condition, msg) \
    do { \
        if (condition) \
            std::cerr << "[DEBUG] " << __FILE__ << ":" << __LINE__ << " - " << msg << std::endl; \
    } while(0)

// 变量值输出宏
#define DEBUG_VAR(var) \
    std::cerr << "[DEBUG] " << __FILE__ << ":" << __LINE__ << " - " << #var << " = " << var << std::endl

// 函数进入和退出跟踪
#define FUNCTION_TRACE \
    std::cerr << "[TRACE] " << __FILE__ << ":" << __LINE__ << " - Entering " << __func__ << std::endl; \
    auto trace_exit = std::make_unique<FunctionTraceExit>(__func__)

// 辅助类，用于函数退出跟踪
class FunctionTraceExit {
public:
    FunctionTraceExit(const char* func_name) : func_name_(func_name) {}
    ~FunctionTraceExit() {
        std::cerr << "[TRACE] " << __FILE__ << ":" << __LINE__ << " - Exiting " << func_name_ << std::endl;
    }
private:
    const char* func_name_;
};
