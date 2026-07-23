#pragma once

#include <string>
#include <map>
#include <vector>
#include <functional>

namespace wrapsplash {

struct HttpResponse {
    long status_code = 0;
    std::string status_text;
    std::string body;
    std::map<std::string, std::string> headers;
};

struct HttpConfig {
    std::map<std::string, std::string> headers;
    long timeout_ms = 10000;
    int retries = 2;
    int retry_delay_ms = 100;
};

class HttpClient {
public:
    explicit HttpClient(const HttpConfig& config = {});

    HttpResponse request(
        const std::string& url,
        const std::string& method,
        const std::map<std::string, std::string>& query_params = {},
        const std::string& body = ""
    );

private:
    HttpConfig config_;

    static std::string build_query_string(const std::map<std::string, std::string>& params);
    void sleep_ms(int ms);
};

} // namespace wrapsplash
