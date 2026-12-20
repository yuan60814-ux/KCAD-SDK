cmake_minimum_required(VERSION 3.22)
project(KcadPublicSdk VERSION 0.5.0 LANGUAGES C CXX)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The KCAD 2027 Windows SDK requires a Windows x64 compiler.")
endif()
include(CheckCSourceCompiles)
check_c_source_compiles("
    #if !defined(_M_X64) && !defined(__x86_64__)
    #error Not an x64 compiler
    #endif
    int main(void) { return 0; }
" KCAD_X64)
if(NOT KCAD_X64)
    message(FATAL_ERROR "Use an x64 toolchain.")
endif()

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
function(kcad_sample name source standard)
    add_library(${name}_plugin MODULE ${source})
    target_compile_features(${name}_plugin PRIVATE ${standard})
    set_target_properties(${name}_plugin PROPERTIES PREFIX "")
    if(MSVC)
        target_compile_options(${name}_plugin PRIVATE /utf-8 /W4)
    elseif(MINGW)
        target_compile_options(${name}_plugin PRIVATE -Wall -Wextra)
        target_link_options(${name}_plugin PRIVATE -static-libgcc
            "$<$<LINK_LANGUAGE:CXX>:-static-libstdc++>" "$<$<CONFIG:Release>:-s>"
            -Wl,--no-insert-timestamp)
    endif()
    install(TARGETS ${name}_plugin LIBRARY DESTINATION bin RUNTIME DESTINATION bin)
endfunction()

kcad_sample(menu menu.c c_std_11)
kcad_sample(hello hello.cpp cxx_std_17)
kcad_sample(geometry geometry.cpp cxx_std_17)
