cmake_minimum_required(VERSION 3.19)
project(study_mate LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(study_mate
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    progress_tracker.cpp
    progress_tracker.h
    structures.h
    data.cpp
    data.h
)

target_link_libraries(study_mate
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS study_mate
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET study_mate
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cinnamoroll.png ${CMAKE_CURRENT_BINARY_DIR}/cinnamoroll.png COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/miffy.png ${CMAKE_CURRENT_BINARY_DIR}/miffy.png COPYONLY)
