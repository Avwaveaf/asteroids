cmake_minimum_required(VERSION 3.15)
project(Asteroids)

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add Homebrew paths for M2 Macs
set(CMAKE_PREFIX_PATH "/opt/homebrew")
include_directories(/opt/homebrew/include)
link_directories(/opt/homebrew/lib)

# Find SFML 3 package
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

# Include project headers
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/GameObject.cpp
    src/Ship.cpp
    src/Asteroid.cpp
    src/Bullet.cpp
    src/Particle.cpp
)

# Create executable
add_executable(asteroids ${SOURCES})

# Link SFML libraries
target_link_libraries(asteroids PRIVATE SFML::Graphics SFML::Window SFML::System)