cmake_minimum_required(VERSION 3.16)
project(tactics_board LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# --- GLFW ---------------------------------------------------------------
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE) 
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

# --- glm ----------------------------------------------------------------
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

# --- glad (glad2) -------------------------------------------------------
# glad2 provides the glad_add_library() helper once made available; we
# generate a GL 4.3 core loader against it.
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        v2.0.8
)
FetchContent_MakeAvailable(glad)
glad_add_library(glad_gl_core_43 REPRODUCIBLE API gl:core=4.3)

# --- executable ---------------------------------------------------------
add_executable(tactics_board main.cpp)
target_link_libraries(tactics_board PRIVATE glfw glm::glm glad_gl_core_43)
