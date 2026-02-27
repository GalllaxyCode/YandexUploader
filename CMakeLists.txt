cmake_minimum_required(VERSION 3.15)
project(YandexUploader) # This sets ${PROJECT_NAME} to "YandexUploader"

set(CMAKE_CXX_STANDARD 20) # Arch is modern, let's use C++20!

include(FetchContent)

# 1. FIND SYSTEM LIBRARIES
find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

# 2. DECLARE EXTERNAL LIBRARIES
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.4
)
FetchContent_Declare(
    cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.10.x
)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

# 3. DOWNLOAD/PREPARE THEM
FetchContent_MakeAvailable(imgui cpr nlohmann_json)

# 4. DEFINE IMGUI SOURCE FILES
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

# 5. CREATE THE EXECUTABLE (Must happen before target_include/link)
add_executable(${PROJECT_NAME} src/main.cpp ${IMGUI_SOURCES})

# 6. CONFIGURE HEADERS
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${imgui_SOURCE_DIR} 
    ${imgui_SOURCE_DIR}/backends
)

# 7. LINK EVERYTHING
target_link_libraries(${PROJECT_NAME} PRIVATE 
    glfw 
    OpenGL::GL 
    cpr::cpr 
    nlohmann_json::nlohmann_json
)