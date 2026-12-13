export module mini.core:logger_platform;

import :string_view;
import :string;

namespace mini {

class CORE_API LoggerBase {
private:
    String m_category;

protected:
    LoggerBase(StringView) noexcept;
    ~LoggerBase() noexcept = default;

    void printMessage(byte, StringView) noexcept;
};

} // namespace mini