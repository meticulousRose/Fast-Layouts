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