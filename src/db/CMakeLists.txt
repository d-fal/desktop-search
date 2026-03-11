add_library(search_db search_db.cpp)
target_include_directories(search_db PRIVATE include)
target_include_directories(search_db INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Find SQLite3
find_package(SQLite3 REQUIRED)
target_include_directories(search_db PRIVATE ${SQLite3_INCLUDE_DIRS})
target_link_libraries(search_db PRIVATE SQLite::SQLite3)