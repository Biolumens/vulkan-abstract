# CMakeList.txt : CMake project for Jank, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.11)
set(CMAKE_CXX_STANDARD 20)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project (
	"Jank"
	VERSION 1.0
	LANGUAGES CXX
)

find_package(Vulkan REQUIRED)

include(FetchContent)

set(SDL_STATIC ON)
set(SDL_SHARED OFF)
FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.2.24
)

FetchContent_Declare(
	glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG a532f5b1cf27d6a3c099437e6959cf7e398a0a67 # 1.0.2
)

FetchContent_Declare(
	imgui
	GIT_REPOSITORY https://github.com/ocornut/imgui.git 
	GIT_TAG v1.92.4-docking
)

FetchContent_MakeAvailable(SDL3)
FetchContent_MakeAvailable(glm)
FetchContent_MakeAvailable(imgui)

file(GLOB imgui_SRC CONFIGURE_DEPENDS ${imgui_SOURCE_DIR}/*.cpp)
add_library(
	imgui
	${imgui_SRC}
	${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
	${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp 
 "src/vulkan_util.cpp")
target_link_libraries(imgui PUBLIC Vulkan::Vulkan SDL3::SDL3)
target_include_directories(
	imgui PUBLIC
	${imgui_SOURCE_DIR}
	${imgui_SOURCE_DIR}/backends
	${SDL3_SOURCE_DIR}/include
	${Vulkan_INCLUDE_DIRS}
)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_executable(${CMAKE_PROJECT_NAME} ${SRC_FILES} "src/vulkan_util.cpp")
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE 
	imgui
	Vulkan::Vulkan
	SDL3::SDL3
)
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE 
	${Vulkan_INCLUDE_DIRS}
	${glm_SOURCE_DIR}
	${SDL3_SOURCE_DIR}/include
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
