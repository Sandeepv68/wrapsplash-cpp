#pragma once

#include <stdexcept>
#include <string>

namespace wrapsplash {

struct ErrorOptions {
    std::string cause;
    int status_code = 0;
    std::string status_text;
};

class WrapSplashError : public std::runtime_error {
public:
    int status_code;
    std::string status_text;
    std::string cause;

    explicit WrapSplashError(
        const std::string& message,
        const ErrorOptions& options = {}
    )
        : std::runtime_error(message)
        , status_code(options.status_code)
        , status_text(options.status_text)
        , cause(options.cause)
    {}

    WrapSplashError(
        const std::string& message,
        int code,
        const std::string& text = "",
        const std::string& cause_msg = ""
    )
        : std::runtime_error(message)
        , status_code(code)
        , status_text(text)
        , cause(cause_msg)
    {}
};

} // namespace wrapsplash
