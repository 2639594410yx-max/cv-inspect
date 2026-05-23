cmake_minimum_required(VERSION 3.16)

project(cv_inspect VERSION 0.1.0 LANGUAGES CXX)

option(CVDI_ENABLE_HALCON "Enable the optional HALCON vision backend adapter" OFF)
option(CVDI_BUILD_DESKTOP "Build the Qt/QML desktop frontend when Qt is available" ON)
option(CVDI_BUILD_TESTS "Build tests and register CTest entries" ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/Dependencies.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/GitVersion.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/ProjectWarnings.cmake)

cvdi_find_dependencies()
cvdi_resolve_git_sha(CVDI_GIT_SHA)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/cvdi/Version.hpp
    @ONLY
)

add_library(cvdi_core
    src/core/Algorithm/DefectFeatures.cpp
    src/core/DefectInspector.cpp
    src/core/HalconVisionBackend.cpp
    src/core/Logger.cpp
    src/core/OpenCvVisionBackend.cpp
    src/core/Profile.cpp
    src/core/ReportWriter.cpp
)
add_library(cvdi::core ALIAS cvdi_core)

target_include_directories(cvdi_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_BINARY_DIR}/generated
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(cvdi_core PUBLIC ${OpenCV_LIBS})
if(CVDI_ENABLE_HALCON)
    target_compile_definitions(cvdi_core PUBLIC CVDI_ENABLE_HALCON=1)
    message(STATUS "CVDI_ENABLE_HALCON=ON: building with HALCON backend extension points")
else()
    target_compile_definitions(cvdi_core PUBLIC CVDI_ENABLE_HALCON=0)
endif()

add_executable(defect_inspector apps/cli/defect_inspector_main.cpp)
target_link_libraries(defect_inspector PRIVATE cvdi::core)

add_executable(generate_sample apps/cli/generate_sample.cpp)
target_link_libraries(generate_sample PRIVATE ${OpenCV_LIBS})

add_executable(evaluate_defects apps/cli/evaluate_defects.cpp)
target_link_libraries(evaluate_defects PRIVATE cvdi::core)

add_executable(run_inspection_job apps/cli/run_inspection_job.cpp)
target_link_libraries(run_inspection_job PRIVATE cvdi::core)

add_custom_target(cvdi_cli
    DEPENDS
        defect_inspector
        generate_sample
        evaluate_defects
        run_inspection_job
)

if(CVDI_BUILD_TESTS)
    add_executable(cvdi_tests tests/test_defect_inspector.cpp)
    target_link_libraries(cvdi_tests PRIVATE cvdi::core)
endif()

if(CVDI_BUILD_DESKTOP AND Qt6_FOUND)
    qt_standard_project_setup(REQUIRES 6.5)
    if(COMMAND qt_policy)
        qt_policy(SET QTP0004 NEW)
    endif()

    qt_add_executable(defect_inspector_qml
        apps/desktop/main.cpp
        apps/desktop/InspectionController.cpp
    )
    set_target_properties(defect_inspector_qml PROPERTIES
        WIN32_EXECUTABLE TRUE
    )

    target_include_directories(defect_inspector_qml PRIVATE apps/desktop)
    target_link_libraries(defect_inspector_qml
        PRIVATE
            cvdi::core
            Qt6::Concurrent
            Qt6::Quick
            Qt6::Qml
    )

    set_source_files_properties(apps/desktop/qml/Components/AppTheme.qml
        PROPERTIES
            QT_QML_SINGLETON_TYPE TRUE
    )

    qt_add_qml_module(defect_inspector_qml
        URI CvDefectInspector
        VERSION 1.0
        QML_FILES
            apps/desktop/qml/Main.qml
            apps/desktop/qml/Components/AppTheme.qml
            apps/desktop/qml/Components/AppPanel.qml
            apps/desktop/qml/Components/WorkbenchHeader.qml
            apps/desktop/qml/Components/EmptyState.qml
            apps/desktop/qml/Components/BusyOverlay.qml
            apps/desktop/qml/Components/PrimaryButton.qml
            apps/desktop/qml/Components/MetricTile.qml
            apps/desktop/qml/Components/InsightBanner.qml
            apps/desktop/qml/Components/InspectionLens.qml
            apps/desktop/qml/Components/RailItem.qml
            apps/desktop/qml/Components/DefectCard.qml
            apps/desktop/qml/Components/StageStep.qml
            apps/desktop/qml/Components/SegmentSelector.qml
            apps/desktop/qml/Components/StatusPill.qml
            apps/desktop/qml/Components/HistoryList.qml
            apps/desktop/qml/Components/WorkspaceRail.qml
            apps/desktop/qml/Components/PreviewFrame.qml
            apps/desktop/qml/Components/SectionHeader.qml
    )

    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/DeployQt.cmake)
    cvdi_add_qt_deploy_target(defect_inspector_qml)
    add_custom_target(cvdi_desktop DEPENDS defect_inspector_qml)
elseif(NOT CVDI_BUILD_DESKTOP)
    message(STATUS "CVDI_BUILD_DESKTOP=OFF, skipping defect_inspector_qml")
else()
    message(STATUS "Qt6 Quick/Qml not found, skipping defect_inspector_qml")
endif()

install(TARGETS
    defect_inspector
    generate_sample
    evaluate_defects
    run_inspection_job
    RUNTIME DESTINATION bin
)
if(TARGET defect_inspector_qml)
    install(TARGETS defect_inspector_qml RUNTIME DESTINATION bin)
endif()
install(DIRECTORY samples workplace docs DESTINATION .)
install(FILES README.md LICENSE DESTINATION .)

set(CPACK_PACKAGE_NAME "cv-inspect")
set(CPACK_PACKAGE_VENDOR "cv-inspect")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}")
set(CPACK_GENERATOR "ZIP")
include(CPack)

if(CVDI_BUILD_TESTS)
    enable_testing()
    add_test(NAME cvdi_tests COMMAND cvdi_tests)
    add_test(NAME cvdi_cli_doctor COMMAND defect_inspector --doctor)
    set_tests_properties(cvdi_cli_doctor PROPERTIES
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )
    if(WIN32)
        set_tests_properties(cvdi_tests cvdi_cli_doctor PROPERTIES
            ENVIRONMENT_MODIFICATION
                "PATH=path_list_prepend:D:/code/sln/3rdparty/opencv/4.12.0/build/x64/vc16/bin"
        )
    endif()
endif()

cvdi_enable_project_warnings(cvdi_core)
cvdi_enable_project_warnings(defect_inspector)
cvdi_enable_project_warnings(generate_sample)
cvdi_enable_project_warnings(evaluate_defects)
cvdi_enable_project_warnings(run_inspection_job)
cvdi_enable_project_warnings(cvdi_tests)
cvdi_enable_project_warnings(defect_inspector_qml)
