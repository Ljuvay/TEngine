cmake_minimum_required(VERSION 3.20)

if (POLICY CMP0141)
	cmake_policy(SET CMP0141 NEW)
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(TEngine LANGUAGES C CXX)

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(TEngine
    ${SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/glad.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/stb_image/stb_image_impl.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui_draw.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui_tables.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui_widgets.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui_impl_glfw.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/external/ImGui/imgui_impl_opengl3.cpp"
)

target_include_directories(TEngine PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/src 
	${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
	${CMAKE_CURRENT_SOURCE_DIR}/external/glfw/include
	${CMAKE_CURRENT_SOURCE_DIR}/external/glm
	${CMAKE_CURRENT_SOURCE_DIR}/external/stb_image
	${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_compile_definitions(TEngine PRIVATE 
	PROJECT_ROOT="${CMAKE_SOURCE_DIR}"
	RES_DIR="${CMAKE_SOURCE_DIR}/res"
)

set_target_properties(TEngine PROPERTIES 
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON 
	CXX_EXTENSIONS OFF
)

find_package(Threads REQUIRED)
add_subdirectory(external/glfw)
target_link_libraries(TEngine PRIVATE
	Threads::Threads
	glfw)

if (MSVC)
	string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()

target_compile_options(TEngine PRIVATE 
	$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/W4>
	$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Wall -Wextra>
)

include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_ok OUTPUT ipo_msg)
if(ipo_ok)
	set_property(TARGET TEngine PROPERTY
	INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
endif()