#pragma once

#include <string>
#include <optional>
#include <functional>
#include <nlohmann/json.hpp>
#include "wrapsplash_error.hpp"

namespace wrapsplash {

using json = nlohmann::json;

struct InitOptions {
    std::string access_key;
    std::string secret_key;
    std::string redirect_uri;
    std::string code;
    std::string bearer_token;
    long timeout_ms = 10000;
    int retries = 2;
    int retry_delay_ms = 100;
};

class WrapSplash {
public:
    WrapSplash();
    ~WrapSplash();

    void init(const InitOptions& options);

    json generate_bearer_token();

    // Current User APIs
    json get_current_user_profile();
    json update_current_user_profile(
        const std::string& username = "",
        const std::string& first_name = "",
        const std::string& last_name = "",
        const std::string& email = "",
        const std::string& url = "",
        const std::string& location = "",
        const std::string& bio = "",
        const std::string& instagram_username = ""
    );

    // User APIs
    json get_public_profile(
        const std::string& username,
        std::optional<int> width = std::nullopt,
        std::optional<int> height = std::nullopt
    );
    json get_user_portfolio(const std::string& username);
    json get_user_photos(
        const std::string& username,
        int page = 1,
        int per_page = 10,
        bool stats = false,
        const std::string& resolution = "days",
        int quantity = 30,
        const std::string& order_by = "latest"
    );
    json get_user_liked_photos(
        const std::string& username,
        int page = 1,
        int per_page = 10,
        const std::string& order_by = "latest"
    );
    json get_user_collections(
        const std::string& username,
        int page = 1,
        int per_page = 10
    );
    json get_user_statistics(
        const std::string& username,
        const std::string& resolution = "days",
        int quantity = 30
    );

    // Photo APIs
    json list_photos(
        int page = 1,
        int per_page = 10,
        const std::string& order_by = "latest"
    );
    json list_curated_photos(
        int page = 1,
        int per_page = 10,
        const std::string& order_by = "latest"
    );
    json get_photo(
        const std::string& id,
        std::optional<int> width = std::nullopt,
        std::optional<int> height = std::nullopt,
        const std::string& rect = ""
    );
    json get_random_photo(
        const std::string& collections = "",
        bool featured = false,
        const std::string& username = "",
        const std::string& query = "",
        std::optional<int> width = std::nullopt,
        std::optional<int> height = std::nullopt,
        const std::string& orientation = "landscape",
        int count = 1
    );
    json get_photo_statistics(
        const std::string& id,
        const std::string& resolution = "days",
        int quantity = 30
    );
    json get_photo_link(const std::string& id);
    json update_photo(
        const std::string& id,
        const json& location = json::object(),
        const json& exif = json::object()
    );
    json like_photo(const std::string& id);
    json unlike_photo(const std::string& id);

    // Search APIs
    json search(
        const std::string& query,
        int page = 1,
        int per_page = 10,
        const std::string& collections = "",
        const std::string& orientation = ""
    );
    json search_collections(
        const std::string& query,
        int page = 1,
        int per_page = 10
    );
    json search_users(
        const std::string& query,
        int page = 1,
        int per_page = 10
    );

    // Stats APIs
    json get_stats_totals();
    json get_stats_month();

    // Collection APIs
    json list_collections(int page = 1, int per_page = 10);
    json list_featured_collections(int page = 1, int per_page = 10);
    json list_curated_collections(int page = 1, int per_page = 10);
    json get_collection(const std::string& id);
    json get_curated_collection(const std::string& id);
    json get_collection_photos(
        const std::string& id,
        int page = 1,
        int per_page = 10
    );
    json get_curated_collection_photos(
        const std::string& id,
        int page = 1,
        int per_page = 10
    );
    json list_related_collections(const std::string& id);
    json create_collection(
        const std::string& title,
        const std::string& description = "",
        bool private_collection = false
    );
    json create_new_collection(
        const std::string& title,
        const std::string& description = "",
        bool private_collection = false
    );
    json update_collection(
        const std::string& id,
        const std::string& title,
        const std::string& description = "",
        bool private_collection = false
    );
    json delete_collection(const std::string& id);
    json add_photo_to_collection(
        const std::string& collection_id,
        const std::string& photo_id
    );
    json remove_photo_from_collection(
        const std::string& collection_id,
        const std::string& photo_id
    );

private:
    std::string api_location_;
    std::string bearer_token_url_;
    std::string access_key_;
    std::string secret_key_;
    std::string redirect_uri_;
    std::string code_;
    std::string grant_type_;
    std::string bearer_token_;
    long timeout_;
    int retries_;
    int retry_delay_ms_;
    std::map<std::string, std::string> headers_;

    void validate_required(const std::string& value, const std::string& field_name);
    void validate_supported_value(
        const std::string& value,
        const std::vector<std::string>& allowed,
        const std::string& field_name
    );

    static std::string replace_token(const std::string& pattern, const std::string& token);
    static std::map<std::string, std::string> build_query_params(const json& params);

    json fetch_url(
        const std::string& url,
        const std::string& method,
        const json& query_params = json::object(),
        const std::string& body = ""
    );

    static std::string extract_error_message(const std::exception& e);
    WrapSplashError create_wrap_splash_error(const std::exception& e);
};

} // namespace wrapsplash
