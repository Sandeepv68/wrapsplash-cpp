#include <wrapsplash/wrapsplash.hpp>
#include <iostream>

int main() {
    wrapsplash::WrapSplash api;

    api.init({
        .bearer_token = "your-unsplash-bearer-token"
    });

    try {
        std::cout << "Listing collections..." << std::endl;
        auto collections = api.list_collections(1, 3);

        for (const auto& col : collections) {
            std::cout << "\n--- Collection ---" << std::endl;
            std::cout << "ID: " << col["id"] << std::endl;
            std::cout << "Title: " << col["title"] << std::endl;
            std::cout << "Total Photos: " << col["total_photos"] << std::endl;
        }
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cerr << "Status: " << e.status_code << " " << e.status_text << std::endl;
    }

    try {
        std::cout << "\n\nCreating a new collection..." << std::endl;
        auto new_collection = api.create_collection(
            "My C++ Collection",
            "A collection created using wrapsplash++",
            false
        );
        std::cout << "Created: " << new_collection.dump(2) << std::endl;

        std::string collection_id = new_collection["id"];

        std::cout << "\n\nAdding a photo to collection..." << std::endl;
        auto add_result = api.add_photo_to_collection(collection_id, "g3PyXO4A0yc");
        std::cout << "Add result: " << add_result.dump(2) << std::endl;

        std::cout << "\n\nGetting collection photos..." << std::endl;
        auto photos = api.get_collection_photos(collection_id, 1, 5);
        std::cout << "Photos: " << photos.dump(2) << std::endl;

        std::cout << "\n\nDeleting collection..." << std::endl;
        auto delete_result = api.delete_collection(collection_id);
        std::cout << "Delete result: " << delete_result.dump(2) << std::endl;

    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::cerr << "Status: " << e.status_code << " " << e.status_text << std::endl;
    }

    try {
        std::cout << "\n\nListing featured collections..." << std::endl;
        auto featured = api.list_featured_collections(1, 2);

        for (const auto& col : featured) {
            std::cout << "\n--- Featured Collection ---" << std::endl;
            std::cout << "ID: " << col["id"] << std::endl;
            std::cout << "Title: " << col["title"] << std::endl;
        }
    } catch (const wrapsplash::WrapSplashError& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
