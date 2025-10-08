#ifndef BREAKPADEASY_CRASH_HANDLER_H_
#define BREAKPADEASY_CRASH_HANDLER_H_

#include <string>
#include <memory>

namespace BreakpadEasy {

class CrashHandlerImpl;

/**
 * @brief 崩溃处理器类，提供简单的接口来处理程序崩溃
 */
class CrashHandler {
public:
    /**
     * @brief 构造函数
     * @param dump_path 崩溃转储文件保存路径
     * @param enable_upload 是否启用自动上传（默认禁用）
     */
    explicit CrashHandler(const std::string& dump_path, bool enable_upload = false);

    /**
     * @brief 析构函数
     */
    ~CrashHandler();

    /**
     * @brief 设置额外的崩溃信息
     * @param key 信息键
     * @param value 信息值
     */
    void SetCustomInfo(const std::string& key, const std::string& value);

    /**
     * @brief 手动生成崩溃转储
     * @return 是否成功生成转储文件
     */
    bool WriteMinidump();

    /**
     * @brief 获取最后一次生成的转储文件路径
     * @return 转储文件路径
     */
    std::string GetLastDumpPath() const;

private:
    std::unique_ptr<CrashHandlerImpl> impl_;
};

} // namespace BreakpadEasy

#endif // BREAKPADEASY_CRASH_HANDLER_H_
