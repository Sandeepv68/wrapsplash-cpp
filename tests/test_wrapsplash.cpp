#include <gtest/gtest.h>
#include <wrapsplash/wrapsplash.hpp>
#include <wrapsplash/sha256.hpp>
#include <wrapsplash/url_config.hpp>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

TEST(SHA256Test, ComputesCorrectHash) {
    std::string input = "test-input";
    std::string hash = wrapsplash::compute_sha256(input);

    EXPECT_EQ(hash.length(), 64u);
    EXPECT_EQ(hash, "ae1608896372720b6ebb58261e0c0092c608324b0804bc99267c1753990faaa8");
}

TEST(SHA256Test, EmptyString) {
    std::string hash = wrapsplash::compute_sha256("");
    EXPECT_EQ(hash.length(), 64u);
    EXPECT_EQ(hash, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
}

TEST(URLConfigTest, APIEndpointConstants) {
    std::string api_loc = wrapsplash::url_config::API_LOCATION;
    EXPECT_EQ(api_loc, "https://api.unsplash.com/");

    std::string bearer_url = wrapsplash::url_config::BEARER_TOKEN_URL;
    EXPECT_EQ(bearer_url, "https://unsplash.com/oauth/token");

    EXPECT_STREQ(wrapsplash::url_config::USERS_PUBLIC_PROFILE, "users/");
    EXPECT_STREQ(wrapsplash::url_config::LIST_PHOTOS, "photos");
    EXPECT_STREQ(wrapsplash::url_config::SEARCH_PHOTOS, "search/photos");
}

TEST(WrapSplashErrorTest, ConstructorWithMessage) {
    wrapsplash::WrapSplashError error("test error");
    EXPECT_EQ(error.what(), std::string("test error"));
    EXPECT_EQ(error.status_code, 0);
    EXPECT_TRUE(error.status_text.empty());
    EXPECT_TRUE(error.cause.empty());
}

TEST(WrapSplashErrorTest, ConstructorWithStatusCode) {
    wrapsplash::WrapSplashError error("not found", 404, "Not Found", "resource missing");
    EXPECT_EQ(error.what(), std::string("not found"));
    EXPECT_EQ(error.status_code, 404);
    EXPECT_EQ(error.status_text, "Not Found");
    EXPECT_EQ(error.cause, "resource missing");
}

TEST(WrapSplashErrorTest, ConstructorWithOptions) {
    wrapsplash::ErrorOptions opts;
    opts.status_code = 401;
    opts.status_text = "Unauthorized";
    opts.cause = "invalid token";

    wrapsplash::WrapSplashError error("auth failed", opts);
    EXPECT_EQ(error.status_code, 401);
    EXPECT_EQ(error.status_text, "Unauthorized");
    EXPECT_EQ(error.cause, "invalid token");
}

TEST(WrapSplashTest, InitWithBearerToken) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token-123";

    EXPECT_NO_THROW(api.init(opts));
}

TEST(WrapSplashTest, InitWithAccessKeyMissing) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";

    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, InitWithSecretKeyMissing) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "access";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";

    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, InitWithRedirectURIMissing) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "access";
    opts.secret_key = "secret";
    opts.code = "auth-code";

    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, InitWithCodeMissing) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "access";
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";

    EXPECT_THROW(api.init(opts), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, InitWithAccessCredentials) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.access_key = "access";
    opts.secret_key = "secret";
    opts.redirect_uri = "http://example.com";
    opts.code = "auth-code";

    EXPECT_NO_THROW(api.init(opts));
}

TEST(WrapSplashTest, GenerateBearerTokenFailsWithoutInit) {
    wrapsplash::WrapSplash api;
    EXPECT_THROW(api.generate_bearer_token(), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetPublicProfileValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_public_profile(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetPhotoValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_photo(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetPhotoLinkValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_photo_link(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, LikePhotoValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.like_photo(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, UnlikePhotoValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.unlike_photo(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, SearchValidatesQuery) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.search(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, SearchCollectionsValidatesQuery) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.search_collections(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, SearchUsersValidatesQuery) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.search_users(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetCollectionValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_collection(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetCuratedCollectionValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_curated_collection(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, DeleteCollectionValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.delete_collection(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, CreateCollectionValidatesTitle) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.create_collection(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, UpdateCollectionValidatesIdAndTitle) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.update_collection("", "title"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.update_collection("id", ""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, AddPhotoToCollectionValidatesIds) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.add_photo_to_collection("", "photo"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.add_photo_to_collection("collection", ""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, RemovePhotoFromCollectionValidatesIds) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.remove_photo_from_collection("", "photo"), wrapsplash::WrapSplashError);
    EXPECT_THROW(api.remove_photo_from_collection("collection", ""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetPhotoStatisticsValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_photo_statistics(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetUserPortfolioValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_user_portfolio(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetUserPhotosValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_user_photos(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetUserLikedPhotosValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_user_liked_photos(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetUserCollectionsValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_user_collections(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, GetUserStatisticsValidatesUsername) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.get_user_statistics(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, ListRelatedCollectionsValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.list_related_collections(""), wrapsplash::WrapSplashError);
}

TEST(WrapSplashTest, UpdatePhotoValidatesId) {
    wrapsplash::WrapSplash api;
    wrapsplash::InitOptions opts;
    opts.bearer_token = "test-token";
    api.init(opts);

    EXPECT_THROW(api.update_photo(""), wrapsplash::WrapSplashError);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
