#include "wrapsplash/http_client.hpp"

#include <curl/curl.h>
#include <thread>
#include <chrono>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <cctype>

namespace {

size_t write_callback(char* ptr, size_t size, size_t nmemb, std::string* data) {
    if (nmemb != 0 && size > std::numeric_limits<size_t>::highest() / nmemb) {
        return 0;
    }
    size_t total = size * nmemb;
    data->append(ptr, total);
    return total;
}

size_t header_callback(char* buffer, size_t size, size_t nitems, void* userdata) {
    if (nitems != 0 && size > std::numeric_limits<size_t>::highest() / nitems) {
        return 0;
    }
    size_t total = size * nitems;
    auto* headers = static_cast<std::map<std::string, std::string>*>(userdata);
    std::string header(buffer, total);

    auto pos = header.find(':');
    if (pos != std::string::npos) {
        std::string key = header.substr(0, pos);
        std::string value = header.substr(pos + 1);

        auto trim = [](std::string& s) {
            s.erase(0, s.find_first_not_of(" \t\r\n"));
            s.erase(s.find_last_not_of(" \t\r\n") + 1);
        };

        trim(key);
        trim(value);

        if (!key.empty()) {
            (*headers)[key] = value;
        }
    }

    return total;
}

} // anonymous namespace

namespace wrapsplash {

HttpClient::HttpClient(const HttpConfig& config)
    : config_(config) {}

std::string HttpClient::build_query_string(const std::map<std::string, std::string>& params) {
    std::ostringstream oss;
    bool first = true;

    for (const auto& [key, value] : params) {
        if (value.empty()) continue;

        if (!first) {
            oss << "&";
        }
        first = false;

        char* encoded_key = curl_easy_escape(nullptr, key.c_str(), 0);
        char* encoded_value = curl_easy_escape(nullptr, value.c_str(), 0);

        oss << encoded_key << "=" << encoded_value;

        curl_free(encoded_key);
        curl_free(encoded_value);
    }

    return oss.str();
}

void HttpClient::sleep_ms(int ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

HttpResponse HttpClient::request(
    const std::string& url,
    const std::string& method,
    const std::map<std::string, std::string>& query_params,
    const std::string& body
) {
    std::string full_url = url;
    std::string query_string = build_query_string(query_params);

    if (!query_string.empty()) {
        full_url += "?" + query_string;
    }

    HttpResponse last_response;
    std::exception_ptr last_error;

    for (int attempt = 0; attempt <= config_.retries; ++attempt) {
        CURL* curl = curl_easy_init();
        if (!curl) {
            throw std::runtime_error("Failed to initialize curl");
        }

        std::string response_body;
        std::map<std::string, std::string> response_headers;

        curl_easy_setopt(curl, CURLOPT_URL, full_url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);
        curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_callback);
        curl_easy_setopt(curl, CURLOPT_HEADERDATA, &response_headers);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, config_.timeout_ms);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5L);

        struct curl_slist* header_list = nullptr;
        for (const auto& [key, value] : config_.headers) {
            std::string header_str = key + ": " + value;
            header_list = curl_slist_append(header_list, header_str.c_str());
        }

        if (!header_list) {
            header_list = curl_slist_append(header_list, "Accept: application/json");
        } else {
            bool has_accept = false;
            for (auto* h = header_list; h; h = h->next) {
                if (std::string(h->data).find("Accept:") == 0) {
                    has_accept = true;
                    break;
                }
            }
            if (!has_accept) {
                header_list = curl_slist_append(header_list, "Accept: application/json");
            }
        }

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header_list);

        if (method == "POST") {
            curl_easy_setopt(curl, CURLOPT_POST, 1L);
            if (!body.empty()) {
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
            }
        } else if (method == "PUT") {
            curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PUT");
            if (!body.empty()) {
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
            }
        } else if (method == "DELETE") {
            curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
        } else {
            curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
        }

        CURLcode res = curl_easy_perform(curl);
        long status_code = 0;

        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status_code);

        curl_slist_free_all(header_list);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            last_error = std::make_exception_ptr(
                std::runtime_error(curl_easy_strerror(res))
            );

            if (attempt < config_.retries && config_.retry_delay_ms > 0) {
                sleep_ms(config_.retry_delay_ms);
                continue;
            }

            std::rethrow_exception(last_error);
        }

        last_response.status_code = status_code;
        last_response.body = response_body;
        last_response.headers = response_headers;

        if (status_code >= 200 && status_code < 300) {
            return last_response;
        }

        if (attempt < config_.retries) {
            sleep_ms(config_.retry_delay_ms);
            continue;
        }

        return last_response;
    }

    return last_response;
}

} // namespace wrapsplash
