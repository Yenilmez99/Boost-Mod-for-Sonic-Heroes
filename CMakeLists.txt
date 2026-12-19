cmake_minimum_required(VERSION 3.15)

# --- C++ Project ---
project(SH_boost_workspace VERSION 4.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
    minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG v1.3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(minhook)

add_library(SH_Boost SHARED src/main.cpp src/game.cpp src/config.cpp src/boost.cpp src/hooks.cpp)

set_target_properties(SH_Boost PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/sonicheroes.mechanic.boostforsh"
)

target_link_libraries(SH_Boost PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(SH_Boost PRIVATE minhook)

set_target_properties(SH_Boost PROPERTIES OUTPUT_NAME "SH_Boost")

target_include_directories(SH_Boost PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- Copying Files ---
add_custom_command(TARGET SH_Boost POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${CMAKE_CURRENT_SOURCE_DIR}/src/ModConfig.json"
		"$<TARGET_FILE_DIR:SH_Boost>/ModConfig.json"
		
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${CMAKE_CURRENT_SOURCE_DIR}/src/ConfigSchema.json"
		"$<TARGET_FILE_DIR:SH_Boost>/ConfigSchema.json"

	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${CMAKE_CURRENT_SOURCE_DIR}/src/Preview.png"
		"$<TARGET_FILE_DIR:SH_Boost>/Preview.png"
		
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${CMAKE_CURRENT_SOURCE_DIR}/src/Boost.adx"
		"$<TARGET_FILE_DIR:SH_Boost>/Redirector/dvdroot/bgm/Boost.adx"

	COMMENT "Copying Other Files..."
)