add_executable(basic_usage basic_usage.cpp)
target_link_libraries(basic_usage PRIVATE wrapsplash++)

add_executable(search_photos search_photos.cpp)
target_link_libraries(search_photos PRIVATE wrapsplash++)

add_executable(collections collections.cpp)
target_link_libraries(collections PRIVATE wrapsplash++)
