#pragma once

#include <string>

namespace wrapsplash {
namespace url_config {

constexpr const char* API_LOCATION = "https://api.unsplash.com/";
constexpr const char* BEARER_TOKEN_URL = "https://unsplash.com/oauth/token";

// Users
constexpr const char* USERS_PUBLIC_PROFILE = "users/";
constexpr const char* USERS_PORTFOLIO = "users/:username/portfolio";
constexpr const char* USERS_PHOTOS = "users/:username/photos";
constexpr const char* USERS_LIKED_PHOTOS = "users/:username/likes";
constexpr const char* USERS_COLLECTIONS = "users/:username/collections";
constexpr const char* USERS_STATISTICS = "users/:username/statistics";

// Photos
constexpr const char* LIST_PHOTOS = "photos";
constexpr const char* LIST_CURATED_PHOTOS = "photos/curated";
constexpr const char* GET_A_PHOTO = "photos/:id";
constexpr const char* GET_A_RANDOM_PHOTO = "photos/random";
constexpr const char* GET_A_PHOTO_STATISTICS = "photos/:id/statistics";
constexpr const char* GET_A_PHOTO_DOWNLOAD_LINK = "photos/:id/download";
constexpr const char* UPDATE_A_PHOTO = "photos/:id";
constexpr const char* LIKE_A_PHOTO = "photos/:id/like";
constexpr const char* UNLIKE_A_PHOTO = "photos/:id/like";

// Search
constexpr const char* SEARCH_PHOTOS = "search/photos";
constexpr const char* SEARCH_COLLECTIONS = "search/collections";
constexpr const char* SEARCH_USERS = "search/users";

// Current User
constexpr const char* CURRENT_USER_PROFILE = "me";
constexpr const char* UPDATE_CURRENT_USER_PROFILE = "me";

// Stats
constexpr const char* STATS_TOTALS = "stats/total";
constexpr const char* STATS_MONTH = "stats/month";

// Collections
constexpr const char* LIST_COLLECTIONS = "collections";
constexpr const char* LIST_FEATURED_COLLECTIONS = "collections/featured";
constexpr const char* LIST_CURATED_COLLECTIONS = "collections/curated";
constexpr const char* GET_COLLECTION = "collections/:id";
constexpr const char* GET_CURATED_COLLECTION = "collections/curated/:id";
constexpr const char* GET_COLLECTION_PHOTOS = "collections/:id/photos";
constexpr const char* GET_CURATED_COLLECTION_PHOTOS = "collections/curated/:id/photos";
constexpr const char* LIST_RELATED_COLLECTION = "collections/:id/related";
constexpr const char* CREATE_NEW_COLLECTION = "collections";
constexpr const char* UPDATE_EXISTING_COLLECTION = "collections/:id";
constexpr const char* DELETE_COLLECTION = "collections/:id";
constexpr const char* ADD_PHOTO_TO_COLLECTION = "collections/:collection_id/add";
constexpr const char* REMOVE_PHOTO_FROM_COLLECTION = "collections/:collection_id/remove";

} // namespace url_config
} // namespace wrapsplash
