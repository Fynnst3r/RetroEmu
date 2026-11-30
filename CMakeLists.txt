cmake_minimum_required(VERSION 3.22)
project (RetroEmu)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MAIN main.cpp)
file(GLOB_RECURSE SRC src/*.cpp)

add_executable(${PROJECT_NAME} ${MAIN} ${SRC})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_options(${PROJECT_NAME} PRIVATE -Wextra -Werror -Wall)

target_include_directories(${PROJECT_NAME}
  PRIVATE
    inc
)

find_package(SDL2 2.0.7 #[[ Don't know if and what  COMPONENTS needed ]] REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES})

target_include_directories(${PROJECT_NAME} PRIVATE ${SDL2_INCLUDE_DIRS})
