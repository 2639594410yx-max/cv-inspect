function(cvdi_resolve_git_sha output_variable)
    execute_process(
        COMMAND git rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE resolved_sha
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    if(NOT resolved_sha)
        set(resolved_sha "unknown")
    endif()

    set(${output_variable} "${resolved_sha}" PARENT_SCOPE)
endfunction()
