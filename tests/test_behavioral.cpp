#include <gtest/gtest.h>
#include <wrapsplash/http_client.hpp>
#include <wrapsplash/wrapsplash.hpp>
#include <wrapsplash/url_config.hpp>
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <algorithm>
#include <cctype>

using json = nlohmann::json;

class HttpClientTest : public ::testing::Test {
protected:
    wrapsplash::HttpConfig config;

    void SetUp() override {
        config.timeout_ms = 5000;
        config.retries = 1;
        config.retry_delay_ms = 100;
    }
};

TEST_F(HttpClientTest, GetRequestReturns200) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/get", "GET");
    EXPECT_EQ(response.status_code, 200);
    EXPECT_FALSE(response.body.empty());
}

TEST_F(HttpClientTest, PostRequestReturns200) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/post", "POST", {}, "{\"key\":\"value\"}");
    EXPECT_EQ(response.status_code, 200);
    EXPECT_FALSE(response.body.empty());
}

TEST_F(HttpClientTest, GetRequestReturns404) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/status/404", "GET");
    EXPECT_EQ(response.status_code, 404);
}

TEST_F(HttpClientTest, QueryParamsAreUrlEncoded) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/get", "GET", {{"key", "value with spaces"}});
    EXPECT_EQ(response.status_code, 200);
    auto json_response = json::parse(response.body);
    EXPECT_EQ(json_response["args"]["key"], "value with spaces");
}

TEST_F(HttpClientTest, MultipleQueryParamsAreHandled) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/get", "GET",
        {{"page", "1"}, {"per_page", "10"}, {"query", "hello"}});
    EXPECT_EQ(response.status_code, 200);
    auto json_response = json::parse(response.body);
    EXPECT_EQ(json_response["args"]["page"], "1");
    EXPECT_EQ(json_response["args"]["per_page"], "10");
    EXPECT_EQ(json_response["args"]["query"], "hello");
}

TEST_F(HttpClientTest, EmptyQueryParamsNotAddedToUrl) {
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/get", "GET", {{"empty", ""}});
    EXPECT_EQ(response.status_code, 200);
    auto json_response = json::parse(response.body);
    EXPECT_FALSE(json_response["args"].contains("empty"));
}

TEST_F(HttpClientTest, HeadersAreSent) {
    config.headers["X-Custom-Header"] = "test-value";
    wrapsplash::HttpClient client(config);
    auto response = client.request("https://postman-echo.com/headers", "GET");
    EXPECT_EQ(response.status_code, 200);
    auto json_response = json::parse(response.body);
    bool found = false;
    for (auto& [key, value] : json_response["headers"].items()) {
        std::string lower_key = key;
        std::transform(lower_key.begin(), lower_key.end(), lower_key.begin(), ::tolower);
        if (lower_key == "x-custom-header") {
            EXPECT_EQ(value.get<std::string>(), "test-value");
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found) << "X-Custom-Header not found in response headers";
}

TEST_F(HttpClientTest, InvalidUrlThrows) {
    wrapsplash::HttpClient client(config);
    EXPECT_THROW(
        client.request("https://invalid.domain.invalid", "GET"),
        std::runtime_error
    );
}

TEST_F(HttpClientTest, EmptyUrlThrows) {
    wrapsplash::HttpClient client(config);
    EXPECT_THROW(
        client.request("", "GET"),
        std::runtime_error
    );
}

class WrapSplashUrlTest : public ::testing::Test {
protected:
    wrapsplash::WrapSplash api;

    void SetUp() override {
        wrapsplash::InitOptions opts;
        opts.bearer_token = "test-token-12345";
        api.init(opts);
    }
};

TEST_F(WrapSplashUrlTest, GetPhotoBuildsCorrectUrl) {
    wrapsplash::InitOptions opts;
    opts.access_key = "test-access";
    opts.secret_key = "test-secret";
    opts.redirect_uri = "http://example.com";
    opts.code = "test-code";
    wrapsplash::WrapSplash test_api;
    test_api.init(opts);

    EXPECT_THROW(test_api.get_photo(""), wrapsplash::WrapSplashError);
    EXPECT_NO_THROW(test_api.get_photo("abc123"));
}

TEST_F(WrapSplashUrlTest, GetUserProfileBuildsCorrectUrl) {
    EXPECT_THROW(api.get_public_profile(""), wrapsplash::WrapSplashError);
    EXPECT_NO_THROW(api.get_public_profile("testuser"));
}

TEST_F(WrapSplashUrlTest, GetRandomPhotoWithOptionalParams) {
    EXPECT_NO_THROW(api.get_random_photo());
    EXPECT_NO_THROW(api.get_random_photo("1,2,3", true, "", "nature"));
    EXPECT_THROW(api.get_random_photo("", false, "", "", std::nullopt, std::nullopt, "invalid"),
                 wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, SearchPhotosWithOptionalParams) {
    EXPECT_THROW(api.search(""), wrapsplash::WrapSplashError);
    EXPECT_NO_THROW(api.search("nature"));
    EXPECT_NO_THROW(api.search("cars", 1, 20, "", "landscape"));
    EXPECT_THROW(api.search("test", 1, 10, "", "invalid"),
                 wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, CollectionOperationsValidateInputs) {
    EXPECT_NO_THROW(api.list_collections());
    EXPECT_THROW(api.get_collection(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.create_collection(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.update_collection("", "title"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.delete_collection(""), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, PhotoOperationsValidateInputs) {
    EXPECT_THROW(api.get_photo(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_photo_link(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.like_photo(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.unlike_photo(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.update_photo(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_photo_statistics(""), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, UserOperationsValidateInputs) {
    EXPECT_THROW(api.get_user_photos(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_user_liked_photos(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_user_collections(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_user_statistics(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.get_user_portfolio(""), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, SearchOperationsValidateInputs) {
    EXPECT_THROW(api.search(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.search_collections(""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.search_users(""), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashUrlTest, CollectionPhotoOperationsValidateInputs) {
    EXPECT_THROW(api.add_photo_to_collection("", "photo"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.add_photo_to_collection("collection", ""), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.remove_photo_from_collection("", "photo"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.remove_photo_from_collection("collection", ""), wrapsplash::WrapSplashError);
}

class WrapSplashInitTest : public ::testing::Test {};

TEST_F(WrapSplashInitTest, BearerTokenOnly) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "my-token";
    EXPECT_NO_THROW(api.init(opts));
}

TEST_F(WrapSplashInitTest, AllCredentialsRequired) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "key";
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";
    EXPECT_NO_THROW(api.init(opts));
}

TEST_F(WrapSplashInitTest, MissingAccessKeyThrows) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";
    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashInitTest, MissingSecretKeyThrows) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "key";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";
    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashInitTest, MissingRedirectUriThrows) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "key";
    opts.secret_key = "secret";
    opts.code = "auth-code";
    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashInitTest, MissingCodeThrows) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "key";
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";
    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST_F(WrapSplashInitTest, EmptyInitThrows) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

class BearerTokenTest : public ::testing::Test {
protected:
    wrapsplash::WrapSplash api;

    void SetUp() override {
        wrapsplash::InitOptions opts;
        opts.access_key = "test-access-key";
        opts.secret_key = "test-secret-key";
        opts.redirect_uri = "http://localhost:3000/callback";
        opts.code = "test-auth-code";
        api.init(opts);
    }
};

TEST_F(BearerTokenTest, GenerateBearerTokenMakesNetworkCall) {
    wrapsplash::WrapSplash test_api;
    wrapsplash::InitOptions opts;
    opts.access_key = "test-access-key";
    opts.secret_key = "test-secret-key";
    opts.redirect_uri = "http://localhost:3000/callback";
    opts.code = "test-auth-code";
    test_api.init(opts);

    auto result = test_api.generate_bearer_token();
    EXPECT_TRUE(result.is_object());
}

TEST_F(BearerTokenTest, GenerateBearerTokenRequiresAllFields) {
    wrapsplash::WrapSplash api2;
    wrapsplash::InitOptions opts;
    opts.access_key = "key";
    EXPECT_THROW(api2.generate_bearer_token(), wrapsplash::WrapSplashError);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
