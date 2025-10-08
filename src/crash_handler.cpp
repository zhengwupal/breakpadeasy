#include "breakpadeasy/crash_handler.h"
#include "client/linux/handler/exception_handler.h"
#include "client/linux/handler/minidump_descriptor.h"
#include "common/linux/linux_libc_support.h"
#include "third_party/lss/linux_syscall_support.h"

#include <memory>
#include <string>
#include <vector>
#include <utility>

namespace BreakpadEasy {

class CrashHandlerImpl {
public:
    explicit CrashHandlerImpl(const std::string& dump_path, bool enable_upload)
        : descriptor_(dump_path)
        , handler_(new google_breakpad::ExceptionHandler(
              descriptor_,
              nullptr,
              CrashHandlerImpl::MinidumpCallback,
              this,
              true,
              -1
          )) {
        enable_upload_ = enable_upload;
    }

    static bool MinidumpCallback(const google_breakpad::MinidumpDescriptor& descriptor,
                               void* context,
                               bool succeeded) {
        auto* self = static_cast<CrashHandlerImpl*>(context);
        if (succeeded) {
            self->last_dump_path_ = descriptor.path();
            
            // 将自定义信息写入一个额外的文件
            if (!self->custom_info_.empty()) {
                char info_path[4096];
                my_strlcpy(info_path, descriptor.path(), sizeof(info_path));
                my_strlcat(info_path, ".custom_info", sizeof(info_path));
                
                int fd = sys_open(info_path, O_WRONLY | O_CREAT, 0600);
                if (fd != -1) {
                    char buffer[4096];
                    for (const auto& pair : self->custom_info_) {
                        my_strlcpy(buffer, pair.first.c_str(), sizeof(buffer));
                        my_strlcat(buffer, ": ", sizeof(buffer));
                        my_strlcat(buffer, pair.second.c_str(), sizeof(buffer));
                        my_strlcat(buffer, "\n", sizeof(buffer));
                        sys_write(fd, buffer, my_strlen(buffer));
                    }
                    sys_close(fd);
                }
            }
            
            if (self->enable_upload_) {
                // TODO: 实现崩溃报告上传逻辑
            }
        }
        return succeeded;
    }

    void SetCustomInfo(const std::string& key, const std::string& value) {
        for (auto& pair : custom_info_) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        custom_info_.emplace_back(key, value);
    }

    bool WriteMinidump() {
        return handler_ ? handler_->WriteMinidump() : false;
    }

    std::string GetLastDumpPath() const {
        return last_dump_path_;
    }

private:
    google_breakpad::MinidumpDescriptor descriptor_;
    std::unique_ptr<google_breakpad::ExceptionHandler> handler_;
    std::string last_dump_path_;
    bool enable_upload_;
    std::vector<std::pair<std::string, std::string>> custom_info_;
};

CrashHandler::CrashHandler(const std::string& dump_path, bool enable_upload)
    : impl_(new CrashHandlerImpl(dump_path, enable_upload)) {
}

CrashHandler::~CrashHandler() = default;

void CrashHandler::SetCustomInfo(const std::string& key, const std::string& value) {
    impl_->SetCustomInfo(key, value);
}

bool CrashHandler::WriteMinidump() {
    return impl_->WriteMinidump();
}

std::string CrashHandler::GetLastDumpPath() const {
    return impl_->GetLastDumpPath();
}

} // namespace BreakpadEasy