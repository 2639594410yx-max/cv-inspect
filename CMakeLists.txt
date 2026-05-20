cmake_minimum_required(VERSION 3.16)

project(cv_inspect VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED)
find_package(Qt6 QUIET COMPONENTS Quick Qml Concurrent)

execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE CVDI_GIT_SHA
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)
if(NOT CVDI_GIT_SHA)
    set(CVDI_GIT_SHA "unknown")
endif()

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/cvdi/Version.hpp
    @ONLY
)

add_library(cvdi_core
    src/Algorithm/DefectFeatures.cpp
    src/DefectInspector.cpp
    src/Logger.cpp
    src/Profile.cpp
    src/ReportWriter.cpp
)

target_include_directories(cvdi_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_BINARY_DIR}/generated
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(cvdi_core PUBLIC ${OpenCV_LIBS})

add_executable(defect_inspector src/main.cpp)
target_link_libraries(defect_inspector PRIVATE cvdi_core)

add_executable(generate_sample tools/generate_sample.cpp)
target_link_libraries(generate_sample PRIVATE ${OpenCV_LIBS})

add_executable(evaluate_defects tools/evaluate_defects.cpp)
target_link_libraries(evaluate_defects PRIVATE cvdi_core)

add_executable(run_inspection_job tools/run_inspection_job.cpp)
target_link_libraries(run_inspection_job PRIVATE cvdi_core)

add_executable(cvdi_tests tests/test_defect_inspector.cpp)
target_link_libraries(cvdi_tests PRIVATE cvdi_core)

if(Qt6_FOUND)
    qt_standard_project_setup(REQUIRES 6.5)
    if(COMMAND qt_policy)
        qt_policy(SET QTP0004 NEW)
    endif()

    qt_add_executable(defect_inspector_qml
        src/app_qml/main.cpp
        src/app_qml/InspectionController.cpp
    )

    target_include_directories(defect_inspector_qml PRIVATE src/app_qml)
    target_link_libraries(defect_inspector_qml
        PRIVATE
            cvdi_core
            Qt6::Concurrent
            Qt6::Quick
            Qt6::Qml
    )

    set_source_files_properties(qml/Components/AppTheme.qml
        PROPERTIES
            QT_QML_SINGLETON_TYPE TRUE
    )

    qt_add_qml_module(defect_inspector_qml
        URI CvDefectInspector
        VERSION 1.0
        QML_FILES
            qml/Main.qml
            qml/Components/AppTheme.qml
            qml/Components/AppPanel.qml
            qml/Components/WorkbenchHeader.qml
            qml/Components/EmptyState.qml
            qml/Components/BusyOverlay.qml
            qml/Components/PrimaryButton.qml
            qml/Components/MetricTile.qml
            qml/Components/RailItem.qml
            qml/Components/DefectCard.qml
            qml/Components/StageStep.qml
            qml/Components/StatusPill.qml
            qml/Components/HistoryList.qml
            qml/Components/WorkspaceRail.qml
            qml/Components/PreviewFrame.qml
            qml/Components/SectionHeader.qml
    )

    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/DeployQt.cmake)
    cvdi_add_qt_deploy_target(defect_inspector_qml)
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

enable_testing()
add_test(NAME cvdi_tests COMMAND cvdi_tests)
add_test(NAME cvdi_cli_doctor COMMAND defect_inspector --doctor)
set_tests_properties(cvdi_cli_doctor PROPERTIES
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
if(WIN32)
    set_tests_properties(cvdi_tests cvdi_cli_doctor PROPERTIES
        ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:D:/code/sln/3rdparty/opencv/4.12.0/Windows/bin/release"
    )
endif()

if (MSVC)
    target_compile_options(cvdi_core PRIVATE /W4)
    target_compile_options(defect_inspector PRIVATE /W4)
    target_compile_options(generate_sample PRIVATE /W4)
    target_compile_options(evaluate_defects PRIVATE /W4)
    target_compile_options(run_inspection_job PRIVATE /W4)
    target_compile_options(cvdi_tests PRIVATE /W4)
    if(TARGET defect_inspector_qml)
        target_compile_options(defect_inspector_qml PRIVATE /W4)
    endif()
else()
    target_compile_options(cvdi_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(defect_inspector PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(generate_sample PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(evaluate_defects PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(run_inspection_job PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(cvdi_tests PRIVATE -Wall -Wextra -Wpedantic)
    if(TARGET defect_inspector_qml)
        target_compile_options(defect_inspector_qml PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()
