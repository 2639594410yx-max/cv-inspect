function(cvdi_add_qt_deploy_target target_name)
    if(NOT WIN32 OR NOT TARGET ${target_name})
        return()
    endif()

    get_target_property(_qt_qmake Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_qmake}" DIRECTORY)

    add_custom_target(deploy_${target_name}
        COMMAND "${_qt_bin_dir}/windeployqt.exe"
            --qmldir "${CMAKE_CURRENT_SOURCE_DIR}/apps/desktop/qml"
            "$<TARGET_FILE:${target_name}>"
        DEPENDS ${target_name}
        COMMENT "Deploying Qt runtime for ${target_name}"
        VERBATIM
    )
endfunction()
