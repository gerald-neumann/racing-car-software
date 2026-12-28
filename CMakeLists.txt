cmake_minimum_required(VERSION 3.20)
project(rc1_software VERSION 0.5.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wconversion -Werror)
endif()

file(GLOB SOURCES CONFIGURE_DEPENDS
    vehicle_control_unit/*.c inverter/*.c battery_controller/*.c display/*.c lights/*.c)
add_library(rc1 STATIC ${SOURCES})
target_include_directories(rc1 PUBLIC ${CMAKE_SOURCE_DIR})

enable_testing()
file(GLOB TESTS CONFIGURE_DEPENDS tests/test_*.c)
foreach(test_source ${TESTS})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} PRIVATE rc1)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
