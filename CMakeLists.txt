cmake_minimum_required(VERSION 3.16)
project(notoryx_flrc VERSION 0.1.0 LANGUAGES CXX)

option(NOTORYX_FLRC_BUILD_TESTS "Build NOTORYX FLRC host-side tests" ON)

add_library(notoryx_flrc
    src/flrc_profile.cpp
    src/diagnostic_frame.cpp
)
add_library(notoryx::flrc ALIAS notoryx_flrc)

target_include_directories(notoryx_flrc
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(notoryx_flrc PUBLIC cxx_std_17)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(notoryx_flrc PRIVATE -Wall -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(notoryx_flrc PRIVATE /W4)
endif()

if(NOT NOTORYX_FLRC_BUILD_TESTS)
    return()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(flrc_profile_tests
        tests/flrc_profile_tests.cpp
    )
    target_link_libraries(flrc_profile_tests PRIVATE notoryx::flrc)
    target_compile_features(flrc_profile_tests PRIVATE cxx_std_17)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(flrc_profile_tests PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(flrc_profile_tests PRIVATE /W4)
    endif()

    add_test(NAME flrc_profile_tests COMMAND flrc_profile_tests)

    add_executable(diagnostic_frame_tests
        tests/diagnostic_frame_tests.cpp
    )
    target_link_libraries(diagnostic_frame_tests PRIVATE notoryx::flrc)
    target_compile_features(diagnostic_frame_tests PRIVATE cxx_std_17)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(diagnostic_frame_tests PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(diagnostic_frame_tests PRIVATE /W4)
    endif()

    add_test(NAME diagnostic_frame_tests COMMAND diagnostic_frame_tests)

    add_executable(bounded_queue_tests
        tests/bounded_queue_tests.cpp
    )
    target_link_libraries(bounded_queue_tests PRIVATE notoryx::flrc)
    target_compile_features(bounded_queue_tests PRIVATE cxx_std_17)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(bounded_queue_tests PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(bounded_queue_tests PRIVATE /W4)
    endif()

    add_test(NAME bounded_queue_tests COMMAND bounded_queue_tests)

    add_executable(mock_radio_conformance_tests
        tests/mock_radio_conformance_tests.cpp
    )
    target_link_libraries(mock_radio_conformance_tests PRIVATE notoryx::flrc)
    target_compile_features(mock_radio_conformance_tests PRIVATE cxx_std_17)
    target_include_directories(mock_radio_conformance_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tests
    )

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(mock_radio_conformance_tests PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(mock_radio_conformance_tests PRIVATE /W4)
    endif()

    add_test(NAME mock_radio_conformance_tests COMMAND mock_radio_conformance_tests)
endif()
