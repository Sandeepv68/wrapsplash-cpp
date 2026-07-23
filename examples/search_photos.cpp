#include <wrapsplash/wrapsplash.hpp>
#include <iostream>

int main() {
    wrapsplash::WrapSplash api;

    api.init({
        .bearer_token = "your-unsplash-bearer-token"
    });

    try {
        std::cout << "Searching for 'nature' photos..." << std::endl;
        auto results = api.search("nature", 1, 5, "", "landscape");

        if (results.contains("results")) {
            for (const auto& photo : results["results"]) {
                std::cout << "\n--- Photo ---" << std::endl;
                std::cout << "ID: " << photo["id"] << std::endl;
                std::cout << "Description: " << photo.value("description", "N/A") << std::endl;
                std::cout << "URL: " << photo["urls"]["regular"] << std::endl;
            }
        }
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cerr << "Status: " << e.status_code << " " << e.status_text << std::endl;
    }

    try {
        std::cout << "\n\nSearching for 'travel' collections..." << std::endl;
        auto collections = api.search_collections("travel", 1, 3);

        if (collections.contains("results")) {
            for (const auto& col : collections["results"]) {
                std::cout << "\n--- Collection ---" << std::endl;
                std::cout << "ID: " << col["id"] << std::endl;
                std::cout << "Title: " << col["title"] << std::endl;
                std::cout << "Total Photos: " << col["total_photos"] << std::endl;
            }
        }
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    try {
        std::cout << "\n\nSearching for users named 'john'..." << std::endl;
        auto users = api.search_users("john", 1, 3);

        if (users.contains("results")) {
            for (const auto& user : users["results"]) {
                std::cout << "\n--- User ---" << std::endl;
                std::cout << "Username: " << user["username"] << std::endl;
                std::cout << "Name: " << user["name"] << std::endl;
                std::cout << "Total Photos: " << user["total_photos"] << std::endl;
            }
        }
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
