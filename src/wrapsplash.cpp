#include "wrapsplash/wrapsplash.hpp"
#include "wrapsplash/http_client.hpp"
#include "wrapsplash/sha256.hpp"
#include "wrapsplash/url_config.hpp"

#include <algorithm>
#include <sstream>
#include <curl/curl.h>

namespace wrapsplash {

WrapSplash::WrapSplash()
    : api_location_(url_config::API_LOCATION)
    , bearer_token_url_(url_config::BEARER_TOKEN_URL)
    , grant_type_("authorization_code")
    , timeout_(10000)
    , retries_(2)
    , retry_delay_ms_(100)
{}

WrapSplash::~WrapSplash() = default;

void WrapSplash::validate_required(const std::string& value, const std::string& field_name) {
    if (value.empty()) {
        std::string message;
        if (field_name == "id") {
            message = "Parameter : id is required!";
        } else if (field_name == "query") {
            message = "Parameter : query is missing!";
        } else {
            message = "Parameter : " + field_name + " is required and cannot be empty!";
        }
        throw WrapSplashError(message);
    }
}

void WrapSplash::validate_supported_value(
    const std::string& value,
    const std::vector<std::string>& allowed,
    const std::string& field_name
) {
    if (value.empty()) return;

    if (std::find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw WrapSplashError("Parameter : " + field_name + " has an unsupported value!");
    }
}

std::string WrapSplash::replace_token(const std::string& pattern, const std::string& token) {
    std::string result = pattern;
    std::string placeholder;
    bool in_placeholder = false;

    for (char c : pattern) {
        if (c == ':') {
            in_placeholder = true;
            placeholder.clear();
        } else if (in_placeholder && std::isalnum(c)) {
            placeholder += c;
        } else {
            if (in_placeholder && !placeholder.empty()) {
                auto pos = result.find(":" + placeholder);
                if (pos != std::string::npos) {
                    result.replace(pos, placeholder.length() + 1, token);
                }
                in_placeholder = false;
                placeholder.clear();
            }
        }
    }

    if (in_placeholder && !placeholder.empty()) {
        auto pos = result.find(":" + placeholder);
        if (pos != std::string::npos) {
            result.replace(pos, placeholder.length() + 1, token);
        }
    }

    return result;
}

std::map<std::string, std::string> WrapSplash::build_query_params(const json& params) {
    std::map<std::string, std::string> result;

    if (params.is_object()) {
        for (auto& [key, value] : params.items()) {
            if (value.is_null()) continue;
            if (value.is_string() && value.get<std::string>().empty()) continue;

            if (value.is_string()) {
                result[key] = value.get<std::string>();
            } else if (value.is_number_integer()) {
                result[key] = std::to_string(value.get<int>());
            } else if (value.is_number_float()) {
                result[key] = std::to_string(value.get<double>());
            } else if (value.is_boolean()) {
                result[key] = value.get<bool>() ? "true" : "false";
            }
        }
    }

    return result;
}

std::string WrapSplash::extract_error_message(const std::exception& e) {
    return e.what();
}

WrapSplashError WrapSplash::create_wrap_splash_error(const std::exception& e) {
    try {
        const auto& ws_error = dynamic_cast<const WrapSplashError&>(e);
        return ws_error;
    } catch (const std::bad_cast&) {
        return WrapSplashError(
            extract_error_message(e),
            ErrorOptions{.cause = extract_error_message(e)}
        );
    }
}

json WrapSplash::fetch_url(
    const std::string& url,
    const std::string& method,
    const json& query_params,
    const std::string& body
) {
    HttpConfig http_config;
    http_config.headers = headers_;
    http_config.timeout_ms = timeout_;
    http_config.retries = retries_;
    http_config.retry_delay_ms = retry_delay_ms_;

    HttpClient http(http_config);

    auto params = build_query_params(query_params);

    try {
        auto response = http.request(url, method, params, body);

        if (response.status_code == 204) {
            return json{
                {"status", response.status_code},
                {"statusText", "No Content"},
                {"message", "Content Deleted"}
            };
        }

        if (response.status_code == 403) {
            return json{
                {"status", response.status_code},
                {"statusText", "Forbidden"},
                {"message", "Forbidden: insufficient permissions"}
            };
        }

        if (response.body.empty()) {
            return json{
                {"status", response.status_code},
                {"statusText", "No Content"},
                {"message", "Empty response from server"}
            };
        }

        return json::parse(response.body);
    } catch (const std::exception& e) {
        throw create_wrap_splash_error(e);
    }
}

void WrapSplash::init(const InitOptions& options) {
    headers_["Content-type"] = "application/json";
    headers_["X-Requested-With"] = "WrapSplash";

    timeout_ = options.timeout_ms > 0 ? options.timeout_ms : 10000;
    retries_ = options.retries >= 0 ? options.retries : 2;
    retry_delay_ms_ = options.retry_delay_ms >= 0 ? options.retry_delay_ms : 100;

    bearer_token_ = options.bearer_token;

    if (!bearer_token_.empty()) {
        headers_["Authorization"] = "Bearer " + bearer_token_;
        headers_["X-WrapSplash-Header"] = compute_sha256(bearer_token_);
        return;
    }

    if (options.access_key.empty()) {
        throw WrapSplashError("Access Key missing!");
    }
    if (options.secret_key.empty()) {
        throw WrapSplashError("Secret Key missing!");
    }
    if (options.redirect_uri.empty()) {
        throw WrapSplashError("Redirect URI missing!");
    }
    if (options.code.empty()) {
        throw WrapSplashError("Authorization Code missing!");
    }

    access_key_ = options.access_key;
    secret_key_ = options.secret_key;
    redirect_uri_ = options.redirect_uri;
    code_ = options.code;

    headers_["Authorization"] = "Client-ID " + access_key_;
    headers_["X-WrapSplash-Header"] = compute_sha256(access_key_);
}

json WrapSplash::generate_bearer_token() {
    validate_required(access_key_, "access_key");
    validate_required(secret_key_, "secret_key");
    validate_required(redirect_uri_, "redirect_uri");
    validate_required(code_, "code");

    json params = {
        {"client_id", access_key_},
        {"client_secret", secret_key_},
        {"redirect_uri", redirect_uri_},
        {"code", code_},
        {"grant_type", grant_type_}
    };

    auto form_fields = build_query_params(params);
    std::ostringstream oss;
    bool first = true;
    for (const auto& [key, value] : form_fields) {
        if (!first) oss << "&";
        first = false;
        char* ek = curl_easy_escape(nullptr, key.c_str(), 0);
        char* ev = curl_easy_escape(nullptr, value.c_str(), 0);
        oss << ek << "=" << ev;
        curl_free(ek);
        curl_free(ev);
    }

    auto saved_headers = headers_;
    headers_["Content-type"] = "application/x-www-form-urlencoded";
    auto result = fetch_url(bearer_token_url_, "POST", json::object(), oss.str());
    headers_ = saved_headers;
    return result;
}

json WrapSplash::get_current_user_profile() {
    return fetch_url(api_location_ + url_config::CURRENT_USER_PROFILE, "GET");
}

json WrapSplash::update_current_user_profile(
    const std::string& username,
    const std::string& first_name,
    const std::string& last_name,
    const std::string& email,
    const std::string& url,
    const std::string& location,
    const std::string& bio,
    const std::string& instagram_username
) {
    json params = {
        {"username", username},
        {"first_name", first_name},
        {"last_name", last_name},
        {"email", email},
        {"url", url},
        {"location", location},
        {"bio", bio},
        {"instagram_username", instagram_username}
    };

    return fetch_url(api_location_ + url_config::UPDATE_CURRENT_USER_PROFILE, "PUT", params);
}

json WrapSplash::get_public_profile(
    const std::string& username,
    std::optional<int> width,
    std::optional<int> height
) {
    validate_required(username, "username");

    json params = json::object();
    if (width.has_value()) params["w"] = width.value();
    if (height.has_value()) params["h"] = height.value();

    return fetch_url(api_location_ + url_config::USERS_PUBLIC_PROFILE + username, "GET", params);
}

json WrapSplash::get_user_portfolio(const std::string& username) {
    validate_required(username, "username");
    return fetch_url(
        api_location_ + replace_token(url_config::USERS_PORTFOLIO, username),
        "GET"
    );
}

json WrapSplash::get_user_photos(
    const std::string& username,
    int page,
    int per_page,
    bool stats,
    const std::string& resolution,
    int quantity,
    const std::string& order_by
) {
    validate_required(username, "username");

    static const std::vector<std::string> valid_orders = {"latest", "oldest", "popular"};
    validate_supported_value(order_by, valid_orders, "order_by");

    json params = {
        {"page", page},
        {"per_page", per_page},
        {"order_by", order_by},
        {"stats", stats},
        {"resolution", resolution},
        {"quantity", quantity}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::USERS_PHOTOS, username),
        "GET",
        params
    );
}

json WrapSplash::get_user_liked_photos(
    const std::string& username,
    int page,
    int per_page,
    const std::string& order_by
) {
    validate_required(username, "username");

    static const std::vector<std::string> valid_orders = {"latest", "oldest", "popular"};
    validate_supported_value(order_by, valid_orders, "order_by");

    json params = {
        {"page", page},
        {"per_page", per_page},
        {"order_by", order_by}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::USERS_LIKED_PHOTOS, username),
        "GET",
        params
    );
}

json WrapSplash::get_user_collections(
    const std::string& username,
    int page,
    int per_page
) {
    validate_required(username, "username");

    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::USERS_COLLECTIONS, username),
        "GET",
        params
    );
}

json WrapSplash::get_user_statistics(
    const std::string& username,
    const std::string& resolution,
    int quantity
) {
    validate_required(username, "username");

    json params = {
        {"resolution", resolution},
        {"quantity", quantity}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::USERS_STATISTICS, username),
        "GET",
        params
    );
}

json WrapSplash::list_photos(int page, int per_page, const std::string& order_by) {
    static const std::vector<std::string> valid_orders = {"latest", "oldest", "popular"};
    validate_supported_value(order_by, valid_orders, "order_by");

    json params = {
        {"page", page},
        {"per_page", per_page},
        {"order_by", order_by}
    };

    return fetch_url(api_location_ + url_config::LIST_PHOTOS, "GET", params);
}

json WrapSplash::list_curated_photos(int page, int per_page, const std::string& order_by) {
    static const std::vector<std::string> valid_orders = {"latest", "oldest", "popular"};
    validate_supported_value(order_by, valid_orders, "order_by");

    json params = {
        {"page", page},
        {"per_page", per_page},
        {"order_by", order_by}
    };

    return fetch_url(api_location_ + url_config::LIST_CURATED_PHOTOS, "GET", params);
}

json WrapSplash::get_photo(
    const std::string& id,
    std::optional<int> width,
    std::optional<int> height,
    const std::string& rect
) {
    validate_required(id, "id");

    json params = json::object();
    if (width.has_value()) params["w"] = width.value();
    if (height.has_value()) params["h"] = height.value();
    if (!rect.empty()) params["rect"] = rect;

    return fetch_url(
        api_location_ + replace_token(url_config::GET_A_PHOTO, id),
        "GET",
        params
    );
}

json WrapSplash::get_random_photo(
    const std::string& collections,
    bool featured,
    const std::string& username,
    const std::string& query,
    std::optional<int> width,
    std::optional<int> height,
    const std::string& orientation,
    int count
) {
    static const std::vector<std::string> valid_orientations = {"landscape", "portrait", "squarish"};
    validate_supported_value(orientation, valid_orientations, "orientation");

    json params = json::object();
    if (!collections.empty()) params["collections"] = collections;
    params["featured"] = featured;
    if (!username.empty()) params["username"] = username;
    if (!query.empty()) params["query"] = query;
    if (width.has_value()) params["width"] = width.value();
    if (height.has_value()) params["height"] = height.value();
    params["orientation"] = orientation;
    params["count"] = count;

    return fetch_url(api_location_ + url_config::GET_A_RANDOM_PHOTO, "GET", params);
}

json WrapSplash::get_photo_statistics(
    const std::string& id,
    const std::string& resolution,
    int quantity
) {
    validate_required(id, "id");

    json params = {
        {"resolution", resolution},
        {"quantity", quantity}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::GET_A_PHOTO_STATISTICS, id),
        "GET",
        params
    );
}

json WrapSplash::get_photo_link(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::GET_A_PHOTO_DOWNLOAD_LINK, id),
        "GET"
    );
}

json WrapSplash::update_photo(
    const std::string& id,
    const json& location,
    const json& exif
) {
    validate_required(id, "id");

    json params = json::object();

    if (location.is_object()) {
        for (const auto& [key, value] : location.items()) {
            if (!value.is_null()) {
                params["location[" + key + "]"] = value;
            }
        }
    }

    if (exif.is_object()) {
        for (const auto& [key, value] : exif.items()) {
            if (!value.is_null()) {
                params["exif[" + key + "]"] = value;
            }
        }
    }

    return fetch_url(
        api_location_ + replace_token(url_config::UPDATE_A_PHOTO, id),
        "PUT",
        params
    );
}

json WrapSplash::like_photo(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::LIKE_A_PHOTO, id),
        "POST"
    );
}

json WrapSplash::unlike_photo(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::UNLIKE_A_PHOTO, id),
        "DELETE"
    );
}

json WrapSplash::search(
    const std::string& query,
    int page,
    int per_page,
    const std::string& collections,
    const std::string& orientation
) {
    validate_required(query, "query");

    static const std::vector<std::string> valid_orientations = {"landscape", "portrait", "squarish"};
    validate_supported_value(orientation, valid_orientations, "orientation");

    json params = {
        {"query", query},
        {"page", page},
        {"per_page", per_page}
    };

    if (!collections.empty()) params["collections"] = collections;
    if (!orientation.empty()) params["orientation"] = orientation;

    return fetch_url(api_location_ + url_config::SEARCH_PHOTOS, "GET", params);
}

json WrapSplash::search_collections(
    const std::string& query,
    int page,
    int per_page
) {
    validate_required(query, "query");

    json params = {
        {"query", query},
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(api_location_ + url_config::SEARCH_COLLECTIONS, "GET", params);
}

json WrapSplash::search_users(
    const std::string& query,
    int page,
    int per_page
) {
    validate_required(query, "query");

    json params = {
        {"query", query},
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(api_location_ + url_config::SEARCH_USERS, "GET", params);
}

json WrapSplash::get_stats_totals() {
    return fetch_url(api_location_ + url_config::STATS_TOTALS, "GET");
}

json WrapSplash::get_stats_month() {
    return fetch_url(api_location_ + url_config::STATS_MONTH, "GET");
}

json WrapSplash::list_collections(int page, int per_page) {
    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(api_location_ + url_config::LIST_COLLECTIONS, "GET", params);
}

json WrapSplash::list_featured_collections(int page, int per_page) {
    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(api_location_ + url_config::LIST_FEATURED_COLLECTIONS, "GET", params);
}

json WrapSplash::list_curated_collections(int page, int per_page) {
    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(api_location_ + url_config::LIST_CURATED_COLLECTIONS, "GET", params);
}

json WrapSplash::get_collection(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::GET_COLLECTION, id),
        "GET"
    );
}

json WrapSplash::get_curated_collection(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::GET_CURATED_COLLECTION, id),
        "GET"
    );
}

json WrapSplash::get_collection_photos(
    const std::string& id,
    int page,
    int per_page
) {
    validate_required(id, "id");

    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::GET_COLLECTION_PHOTOS, id),
        "GET",
        params
    );
}

json WrapSplash::get_curated_collection_photos(
    const std::string& id,
    int page,
    int per_page
) {
    validate_required(id, "id");

    json params = {
        {"page", page},
        {"per_page", per_page}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::GET_CURATED_COLLECTION_PHOTOS, id),
        "GET",
        params
    );
}

json WrapSplash::list_related_collections(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::LIST_RELATED_COLLECTION, id),
        "GET"
    );
}

json WrapSplash::create_collection(
    const std::string& title,
    const std::string& description,
    bool private_collection
) {
    validate_required(title, "title");

    json params = {
        {"title", title},
        {"description", description},
        {"private", private_collection}
    };

    return fetch_url(api_location_ + url_config::CREATE_NEW_COLLECTION, "POST", params);
}

json WrapSplash::create_new_collection(
    const std::string& title,
    const std::string& description,
    bool private_collection
) {
    return create_collection(title, description, private_collection);
}

json WrapSplash::update_collection(
    const std::string& id,
    const std::string& title,
    const std::string& description,
    bool private_collection
) {
    validate_required(id, "id");
    validate_required(title, "title");

    json params = {
        {"title", title},
        {"description", description},
        {"private", private_collection}
    };

    return fetch_url(
        api_location_ + replace_token(url_config::UPDATE_EXISTING_COLLECTION, id),
        "PUT",
        params
    );
}

json WrapSplash::delete_collection(const std::string& id) {
    validate_required(id, "id");
    return fetch_url(
        api_location_ + replace_token(url_config::DELETE_COLLECTION, id),
        "DELETE"
    );
}

json WrapSplash::add_photo_to_collection(
    const std::string& collection_id,
    const std::string& photo_id
) {
    validate_required(collection_id, "collection_id");
    validate_required(photo_id, "photo_id");

    json params = {{"photo_id", photo_id}};

    return fetch_url(
        api_location_ + replace_token(url_config::ADD_PHOTO_TO_COLLECTION, collection_id),
        "POST",
        params
    );
}

json WrapSplash::remove_photo_from_collection(
    const std::string& collection_id,
    const std::string& photo_id
) {
    validate_required(collection_id, "collection_id");
    validate_required(photo_id, "photo_id");

    json params = {{"photo_id", photo_id}};

    return fetch_url(
        api_location_ + replace_token(url_config::REMOVE_PHOTO_FROM_COLLECTION, collection_id),
        "DELETE",
        params
    );
}

} // namespace wrapsplash
