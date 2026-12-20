function(configure_msvc_wine_intellisense target ipp)
    set(context "${CMAKE_BINARY_DIR}/intellisense/IntelliSenseContext.h")
    file(CONFIGURE OUTPUT "${context}" CONTENT [=[#pragma once
#include <Union/Hook.h>
#include <ZenGin/zGothicAPI.h>
#define GOTHIC_NAMESPACE @GothicNamespace@
]=] @ONLY)

    set(editor "${target}_intellisense_g2a")
    add_library(${editor} OBJECT EXCLUDE_FROM_ALL "${ipp}")
    set_source_files_properties("${ipp}" PROPERTIES LANGUAGE CXX)
    target_compile_options(${editor} PRIVATE "/FI${context}")
    get_target_property(include_dirs ${target} INCLUDE_DIRECTORIES)
    target_include_directories(${editor} PRIVATE ${include_dirs})
    get_target_property(libraries ${target} LINK_LIBRARIES)
    target_link_libraries(${editor} PRIVATE ${libraries})

    set(commands "${CMAKE_SOURCE_DIR}/compile_commands.json")
    if(IS_SYMLINK "${commands}")
        file(REMOVE "${commands}")
    elseif(EXISTS "${commands}")
        message(FATAL_ERROR "${commands} exists and is not a symlink.")
    endif()
    file(CREATE_LINK "${CMAKE_BINARY_DIR}/compile_commands.json" "${commands}" SYMBOLIC)
endfunction()
