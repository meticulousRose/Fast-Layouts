cmake_minimum_required(VERSION 4.0)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

project(Fast_Layouts)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE MODULES CONFIGURE_DEPENDS "src/*.cppm" "external/*.cppm")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp"  "external/*.cpp")

add_library(${PROJECT_NAME} SHARED ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_SCAN_FOR_MODULES ON)
target_sources(${PROJECT_NAME}
        PRIVATE
        FILE_SET CXX_MODULES TYPE CXX_MODULES
        FILES ${MODULES}
)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

# actual larp, will make a pr later to fix this
set(GEODE_FIELD "$ENV{GEODE_SDK}/loader/include/Geode/modify/Field.hpp")
if(EXISTS "${GEODE_FIELD}")
    file(READ "${GEODE_FIELD}" FIELD_CONTENT)
    if(NOT FIELD_CONTENT MATCHES "std::in_place_type")
        string(REPLACE
            "&FieldIntermediate::fieldDestructor"
            "[]() { auto fn = [](void* ptr) { FieldIntermediate::fieldDestructor(ptr); }; return geode::Function<void(void*)>(std::in_place_type<decltype(fn)>, std::move(fn)); }()"
            FIELD_CONTENT
            "${FIELD_CONTENT}"
        )
        file(WRITE "${GEODE_FIELD}" "${FIELD_CONTENT}")
    endif()
endif()
set(GEODE_ASYNC "$ENV{GEODE_SDK}/loader/include/Geode/utils/async.hpp")
if(EXISTS "${GEODE_ASYNC}")
    file(READ "${GEODE_ASYNC}" ASYNC_CONTENT)
    if(NOT ASYNC_CONTENT MATCHES "std::in_place_type")
        string(REGEX REPLACE
                "geode::queueInMainThread\\(std::move\\(\\*m_callback\\)\\);"
                "geode::queueInMainThread(geode::ScheduledFunction(std::in_place_type<Cb>, std::move(*m_callback)));"
                ASYNC_CONTENT "${ASYNC_CONTENT}"
        )
        string(REGEX REPLACE
                "geode::queueInMainThread\\((\\[cb = std::move\\(\\*m_callback\\), result = [^\\{]+\\{([^{}]|\\{[^{}]*\\})*\\})\\);"
                "auto fn = \\1;\n                geode::queueInMainThread(geode::ScheduledFunction(std::in_place_type<decltype(fn)>, std::move(fn)));"
                ASYNC_CONTENT "${ASYNC_CONTENT}"
        )
        string(REGEX REPLACE
                "geode::queueInMainThread\\((\\[cb = std::move\\(\\*m_callback\\)\\] \\{\\})\\);"
                "auto fn = \\1;\n                geode::queueInMainThread(geode::ScheduledFunction(std::in_place_type<decltype(fn)>, std::move(fn)));"
                ASYNC_CONTENT "${ASYNC_CONTENT}"
        )
        file(WRITE "${GEODE_ASYNC}" "${ASYNC_CONTENT}")
    endif()
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})

set_target_properties(${PROJECT_NAME} PROPERTIES DISABLE_PRECOMPILE_HEADERS ON)
target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/external
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
