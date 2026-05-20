function(cvdi_apply_env_path cache_name env_name)
    if(NOT DEFINED ${cache_name} AND DEFINED ENV{${env_name}})
        set(${cache_name} "$ENV{${env_name}}" CACHE PATH "Path imported from ${env_name}" FORCE)
    endif()
endfunction()

function(cvdi_prepare_path_cache cache_name package_name)
    if(DEFINED ${cache_name} AND NOT "${${cache_name}}" STREQUAL "" AND NOT EXISTS "${${cache_name}}")
        message(WARNING
            "${cache_name} points to a missing ${package_name} path:\n"
            "  ${${cache_name}}\n"
            "CMake will ignore this stale cache value and continue searching.")
        unset(${cache_name} CACHE)
    endif()
endfunction()

macro(cvdi_find_dependencies)
    cvdi_apply_env_path(OpenCV_DIR OpenCV_DIR)
    cvdi_apply_env_path(Qt6_DIR Qt6_DIR)
    cvdi_prepare_path_cache(OpenCV_DIR "OpenCV")
    cvdi_prepare_path_cache(Qt6_DIR "Qt")

    find_package(OpenCV QUIET)
    if(NOT OpenCV_FOUND)
        message(FATAL_ERROR
            "OpenCV 4.x was not found.\n"
            "Set OpenCV_DIR to the folder containing OpenCVConfig.cmake, for example:\n"
            "  cmake --preset windows-debug -DOpenCV_DIR=D:/path/to/opencv\n"
            "or set the OpenCV_DIR environment variable before configuring.\n"
            "The previous default used by this project was:\n"
            "  D:/code/sln/3rdparty/opencv/4.12.0/build")
    endif()

    message(STATUS "Found OpenCV ${OpenCV_VERSION} in ${OpenCV_DIR}")
    message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")

    find_package(Qt6 QUIET COMPONENTS Quick Qml Concurrent)
    if(Qt6_FOUND)
        message(STATUS "Found Qt6 in ${Qt6_DIR}")
    else()
        message(STATUS "Qt6 Quick/Qml not found; the QML desktop target will be skipped")
    endif()
endmacro()
