module;

#include <os/log.h>

export module mini.core:logger_platform;

import :string_view;
import :string;

namespace mini {

class CORE_API LoggerBase {
private:
    typedef os_log_t Logger;
    typedef os_log_type_t LogLevel;

    String m_category;
    Logger m_logger;

protected:
    LoggerBase(StringView) noexcept;
    ~LoggerBase() noexcept;

    void printMessage(byte, StringView) noexcept;

private:
    static LogLevel logType(byte) noexcept;
};

} // namespace mini