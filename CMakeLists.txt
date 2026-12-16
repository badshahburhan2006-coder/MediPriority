cmake_minimum_required(VERSION 3.19)
project(MediPriority LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(MediPriority
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    patient.h patient.cpp
    maxheap.h maxheap.cpp
    patientlist.h patientlist.cpp
    patienthashtable.h patienthashtable.cpp
    patientqueue.h patientqueue.cpp
    actionstack.h actionstack.cpp
    patientbst.h patientbst.cpp
    patientsorter.h patientsorter.cpp
    patientmanager.h patientmanager.cpp
    datastorage.h datastorage.cpp
    chartwidget.h chartwidget.cpp
    thememanager.h thememanager.cpp
    dashboardpage.h dashboardpage.cpp
    addpatientpage.h addpatientpage.cpp
    patientrecordspage.h patientrecordspage.cpp
    emergencypage.h emergencypage.cpp
    waitingqueuepage.h waitingqueuepage.cpp
    dsavisualizerpage.h dsavisualizerpage.cpp
    analyticspage.h analyticspage.cpp
    activitylogpage.h activitylogpage.cpp
    settingspage.h settingspage.cpp
)

target_link_libraries(MediPriority
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS MediPriority
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MediPriority
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
