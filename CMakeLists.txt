cmake_minimum_required(VERSION 3.14)
project(kursovaya)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(kursovaya src/main.cpp src/Object.cpp src/Environment.cpp src/PID.cpp src/Socket.cpp)
include(FetchContent)
FetchContent_Declare(sockpp GIT_REPOSITORY https://github.com/fpagliughi/sockpp GIT_TAG e6c4688a576d95f42dd7628cefe68092f6c5cd0f)
FetchContent_MakeAvailable(sockpp)
target_link_libraries(${PROJECT_NAME} PUBLIC sockpp)
target_include_directories(kursovaya PRIVATE include)
add_custom_command(TARGET kursovaya POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:sockpp>
    $<TARGET_FILE_DIR:kursovaya>
    VERBATIM
)