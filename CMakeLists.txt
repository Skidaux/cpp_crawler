cmake_minimum_required(VERSION 3.31)
project(cpp_crawler CXX)

 
find_package(CURL REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(${PROJECT_NAME} main.cpp src/curl.cpp src/helper.cpp src/url.cpp src/crawl.cpp src/transmitter.cpp src/args.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE
  CURL::libcurl
  SQLite3::SQLite3
  nlohmann_json::nlohmann_json
)