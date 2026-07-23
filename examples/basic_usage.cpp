#include <wrapsplash/wrapsplash.hpp>
#include <iostream>

int main() {
    wrapsplash::WrapSplash api;

    api.init({
        .bearer_token = "your-unsplash-bearer-token"
    });

    try {
        auto profile = api.get_public_profile("unsplash");
        std::cout << "Public Profile:" << std::endl;
        std::cout << profile.dump(2) << std::endl;
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cerr << "Status: " << e.status_code << " " << e.status_text << std::endl;
    }

    try {
        auto photo = api.get_photo("g3PyXO4A0yc", 800, 600);
        std::cout << "\nPhoto Details:" << std::endl;
        std::cout << photo.dump(2) << std::endl;
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
