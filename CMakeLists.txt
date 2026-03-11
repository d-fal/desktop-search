cmake_minimum_required(VERSION 3.17)
project(desktop-search VERSION 0.2.0 LANGUAGES C CXX)

option(TESTING "enable/disable " OFF)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -Wall -Wextra -Wconversion ")
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)


include(FindPkgConfig)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED gtkmm-4.0)


include_directories(${GTKMM_INCLUDE_DIRS})

add_custom_target(genexdebug COMMAND ${CMAKE_COMMAND} -E echo "${CMAKE_VERSION}  Hi $<UPPER_CASE:davood>")

add_executable(${PROJECT_NAME} src/main.cpp)
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "desktop-search")

add_subdirectory(src)


if(TESTING)
enable_testing()
add_subdirectory(test)
endif()

target_include_directories(${PROJECT_NAME} PUBLIC
"${PROJECT_BINARY_DIR}" ${GTKMM_LIBRARY_DIRS}
)
add_compile_options(-Wshift-count-overflow -Werror)

target_link_libraries(${PROJECT_NAME} PRIVATE gui search_db ${GTKMM_LIBRARIES})