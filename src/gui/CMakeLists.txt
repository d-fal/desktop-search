add_library(gui window.cpp app.cpp)
target_include_directories(gui PRIVATE include)
target_include_directories(gui INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_include_directories(gui PRIVATE ${GTKMM_INCLUDE_DIRS})
target_link_libraries(gui PRIVATE ${GTKMM_LIBRARIES} search_db)