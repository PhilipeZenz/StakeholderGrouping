cmake_minimum_required(VERSION 3.20)

cmake_policy(SET CMP0141 NEW)

set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
    "$<$<CONFIG:Release>:ProgramDatabase>"
)

project(StakeholderGrouping
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(StakeholderGrouping ${SOURCES})

if(MSVC)
    target_compile_options(StakeholderGrouping PRIVATE /W4)
else()
    target_compile_options(StakeholderGrouping PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MSVC)
	target_link_options(StakeholderGrouping PRIVATE "$<$<CONFIG:Release>:/DEBUG:FULL>")
endif()

set_target_properties(StakeholderGrouping PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/bin"
)

add_custom_command(TARGET StakeholderGrouping POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/stat"
        "$<TARGET_FILE_DIR:StakeholderGrouping>/stat"
)

if(WIN32)
    add_custom_command(TARGET StakeholderGrouping POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            "${CMAKE_SOURCE_DIR}/runOnDedicatedCores.ps1"
            "$<TARGET_FILE_DIR:StakeholderGrouping>/runOnDedicatedCores.ps1"
    )
endif()

if(MSVC)
    add_custom_target(CompilerInfo ALL
        COMMAND ${CMAKE_COMMAND} -E echo
            "========= Compiler Info ========="

        COMMAND ${CMAKE_COMMAND} -E echo
            "Path: ${CMAKE_CXX_COMPILER}"
        COMMAND ${CMAKE_COMMAND} -E echo
            "Version: ${CMAKE_CXX_COMPILER_VERSION}"
        COMMAND ${CMAKE_COMMAND} -E echo
            "Architecture: ${CMAKE_SIZEOF_VOID_P} bytes"

        COMMAND ${CMAKE_COMMAND} -E echo 
            "========== Linker Info =========="
        COMMAND powershell -NoProfile -Command
            "$f = Get-Item '${CMAKE_LINKER}'; Write-Host ('Path: ' + $f.FullName); Write-Host ('Version: ' + $f.VersionInfo.FileVersion); Write-Host ('Architecture: ' + $f.Directory.Name)"
                 
        COMMAND ${CMAKE_COMMAND} -E echo
            "================================="
        VERBATIM
    )
    add_dependencies(StakeholderGrouping CompilerInfo)
endif()

option(ENABLE_SANITIZERS "Enable sanitizers" OFF)

if(ENABLE_SANITIZERS)
    if(MSVC)
        target_compile_options(StakeholderGrouping PRIVATE /fsanitize=address /Zi)
        target_compile_options(StakeholderGrouping PRIVATE /RTC-)
        target_link_options(StakeholderGrouping PRIVATE /INCREMENTAL:NO)
    else()
        target_compile_options(StakeholderGrouping PRIVATE -fsanitize=address -fno-omit-frame-pointer -g)
        target_link_options(StakeholderGrouping PRIVATE -fsanitize=address)
    endif()
endif()

if(ENABLE_SANITIZERS AND MSVC)
    string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
endif()
