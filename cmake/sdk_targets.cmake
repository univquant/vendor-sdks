set(_default_sdk_root "${CMAKE_CURRENT_SOURCE_DIR}")
if(NOT "$ENV{VENDOR_SDK_ROOT}" STREQUAL "")
    set(_default_sdk_root "$ENV{VENDOR_SDK_ROOT}")
elseif(TRADE_API_SDK_ROOT)
    set(_default_sdk_root "${TRADE_API_SDK_ROOT}")
elseif(NOT "$ENV{TRADE_API_SDK_ROOT}" STREQUAL "")
    set(_default_sdk_root "$ENV{TRADE_API_SDK_ROOT}")
endif()
set(VENDOR_SDK_ROOT "${_default_sdk_root}" CACHE PATH
    "Root containing the SDK payload directories listed in sdk_catalog.json")
if(NOT DEFINED VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY)
    set(VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY "" CACHE PATH
        "Optional directory for staging verified SDK runtime libraries")
endif()
cmake_path(ABSOLUTE_PATH VENDOR_SDK_ROOT BASE_DIRECTORY "${CMAKE_SOURCE_DIR}" NORMALIZE)
if(VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY)
    cmake_path(ABSOLUTE_PATH VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY
        BASE_DIRECTORY "${CMAKE_BINARY_DIR}" NORMALIZE)
endif()

set(_catalog_path "${CMAKE_CURRENT_SOURCE_DIR}/sdk_catalog.json")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_catalog_path}")
file(READ "${_catalog_path}" _catalog)
string(JSON _schema GET "${_catalog}" schema_version)
if(NOT _schema EQUAL 1)
    message(FATAL_ERROR "vendor-sdks: unsupported SDK catalog schema ${_schema}")
endif()

string(JSON _bundle_count LENGTH "${_catalog}" bundles)
math(EXPR _last_bundle "${_bundle_count} - 1")
set(_installed_libraries)
foreach(_index RANGE ${_last_bundle})
    string(JSON _bundle MEMBER "${_catalog}" bundles ${_index})
    string(JSON _active GET "${_catalog}" bundles "${_bundle}" active)
    string(TOUPPER "${_bundle}" _option_key)
    set(_release_option "VENDOR_SDK_${_option_key}_RELEASE")
    set(_legacy_release_option "TRADE_API_${_option_key}_RELEASE")
    set(${_release_option} "" CACHE STRING "SDK release override for ${_bundle}")
    if(NOT "${${_release_option}}" STREQUAL "")
        set(_active "${${_release_option}}")
    elseif(NOT "${${_legacy_release_option}}" STREQUAL "")
        set(_active "${${_legacy_release_option}}")
    endif()
    string(JSON _release ERROR_VARIABLE _release_error
        GET "${_catalog}" bundles "${_bundle}" releases "${_active}")
    if(_release_error)
        message(FATAL_ERROR "vendor-sdks: ${_release_option}=${_active} is not in sdk_catalog.json. "
            "Run tools/sdk_catalog.py list to find the active release.")
    endif()
    string(JSON _directory GET "${_release}" payload_directory)
    string(JSON _target_count LENGTH "${_release}" targets)
    math(EXPR _last_target "${_target_count} - 1")
    foreach(_target_index RANGE ${_last_target})
        string(JSON _target MEMBER "${_release}" targets ${_target_index})
        string(JSON _target_config GET "${_release}" targets "${_target}")
        string(JSON _include GET "${_target_config}" include)
        string(JSON _library GET "${_target_config}" library)
        set(_payload "${VENDOR_SDK_ROOT}/${_directory}")
        set(_library_path "${_payload}/${_library}")
        set(_receipt "${CMAKE_CURRENT_BINARY_DIR}/sdk-inputs/${_target}.json")
        set(_fingerprint "${CMAKE_CURRENT_BINARY_DIR}/sdk-inputs/${_target}.selection")
        string(JSON _manifest GET "${_release}" manifest_sha256)
        file(CONFIGURE OUTPUT "${_fingerprint}" CONTENT "${_active}\n${_manifest}\n${_library_path}\n")

        add_library(${_target} INTERFACE)
        target_include_directories(${_target} INTERFACE "${_payload}/${_include}")
        get_filename_component(_link_directory "${_library_path}" DIRECTORY)
        get_filename_component(_link_name "${_library_path}" NAME_WE)
        string(REGEX REPLACE "^lib" "" _link_name "${_link_name}")
        if(VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY)
            target_link_directories(${_target} INTERFACE "${VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY}")
        endif()
        target_link_directories(${_target} INTERFACE "${_link_directory}")
        if(_library_path MATCHES "\\.a$")
            target_link_libraries(${_target} INTERFACE "${_library_path}")
        else()
            target_link_libraries(${_target} INTERFACE "-l${_link_name}")
        endif()
        set_property(TARGET ${_target} APPEND PROPERTY INTERFACE_LINK_DEPENDS "${_fingerprint}")
        set_target_properties(${_target} PROPERTIES VENDOR_SDK_BUNDLE "${_bundle}"
            VENDOR_SDK_RELEASE "${_active}" VENDOR_SDK_LIBRARY "${_library_path}"
            TRADE_API_BUNDLE "${_bundle}" TRADE_API_RELEASE "${_active}"
            TRADE_API_LIBRARY "${_library_path}")
        add_custom_target(verify_sdk_${_target}
            COMMAND "${CMAKE_COMMAND}"
                "-DCATALOG_PATH=${_catalog_path}"
                "-DSDK_ROOT=${VENDOR_SDK_ROOT}"
                "-DSDK_BUNDLE=${_bundle}" "-DSDK_RELEASE=${_active}" "-DSDK_TARGET=${_target}"
                "-DRECEIPT_PATH=${_receipt}"
                "-DRUNTIME_OUTPUT_DIRECTORY=${VENDOR_SDK_RUNTIME_OUTPUT_DIRECTORY}"
                -P "${CMAKE_CURRENT_LIST_DIR}/verify_sdk_inputs.cmake"
            BYPRODUCTS "${_receipt}"
            COMMENT "Verifying SDK inputs for ${_target} (${_active})"
            VERBATIM)
        add_dependencies(${_target} verify_sdk_${_target})
        string(JSON _extra_count ERROR_VARIABLE _no_extra LENGTH "${_target_config}" extra_libraries)
        if(NOT _no_extra AND _extra_count GREATER 0)
            math(EXPR _last_extra "${_extra_count} - 1")
            foreach(_extra_index RANGE ${_last_extra})
                string(JSON _extra GET "${_target_config}" extra_libraries ${_extra_index})
                target_link_libraries(${_target} INTERFACE "${_extra}")
            endforeach()
        endif()
        if(EXISTS "${_library_path}" AND NOT _library_path IN_LIST _installed_libraries)
            install(FILES "${_library_path}" DESTINATION lib)
            list(APPEND _installed_libraries "${_library_path}")
        endif()
    endforeach()
endforeach()
