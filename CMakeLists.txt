cmake_minimum_required(VERSION 3.31)
project(cpp_crawler CXX)

 
find_package(CURL REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(nlohmann_json REQUIRED)

if(NOT TARGET SQLite3::SQLite3)
    add_library(SQLite3::SQLite3 UNKNOWN IMPORTED)
    set_target_properties(SQLite3::SQLite3 PROPERTIES
        IMPORTED_LOCATION "${SQLite3_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${SQLite3_INCLUDE_DIR}"
    )
endif()

add_executable(${PROJECT_NAME} main.cpp src/curl.cpp src/helper.cpp src/url.cpp src/crawl.cpp src/transmitter.cpp src/args.cpp src/store.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE
  CURL::libcurl
  SQLite3::SQLite3
  nlohmann_json::nlohmann_json
)

target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address)