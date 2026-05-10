cmake_minimum_required(VERSION 3.16)
project(MarioGame)

set(CMAKE_CXX_STANDARD 17)

# Find SFML
find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

# Add executable
add_executable(MarioGame src/main.cpp src/player.cpp src/platform.cpp src/Enemy.cpp src/coin.cpp src/Rickshaw.cpp src/StrayDog.cpp)

# Link SFML
target_link_libraries(MarioGame PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)