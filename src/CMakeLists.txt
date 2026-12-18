set(SOURCES
    main.cpp
    clock_widget.cpp
    config_manager.cpp
    window_helper.cpp
)

set(HEADERS
    clock_widget.h
    config_manager.h
    window_helper.h
)

if(WIN32)
    list(APPEND SOURCES window_helper_windows.cpp)
    list(APPEND HEADERS window_helper_windows.h)
elseif(APPLE)
    list(APPEND SOURCES window_helper_macos.mm)
    list(APPEND HEADERS window_helper_macos.h)
else()
    list(APPEND SOURCES window_helper_linux.cpp)
    list(APPEND HEADERS window_helper_linux.h)
endif()

qt_add_executable(Clouck WIN32 MACOSX_BUNDLE
    ${SOURCES}
    ${HEADERS}
)

target_include_directories(Clouck PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(WIN32)
    target_link_libraries(Clouck PRIVATE user32 dwmapi)
elseif(APPLE)
    target_link_libraries(Clouck PRIVATE "-framework AppKit" "-framework CoreGraphics")
    set_target_properties(Clouck PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_SOURCE_DIR}/Info.plist.in
        MACOSX_BUNDLE_GUI_IDENTIFIER com.clouck.app
        MACOSX_BUNDLE_BUNDLE_NAME Clouck
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
    )
else()
    find_package(X11 REQUIRED)
    target_include_directories(Clouck PRIVATE ${X11_INCLUDE_DIR})
    target_link_libraries(Clouck PRIVATE ${X11_LIBRARIES})
    if(TARGET X11::Xfixes)
        target_link_libraries(Clouck PRIVATE X11::Xfixes)
    else()
        target_link_libraries(Clouck PRIVATE Xfixes)
    endif()
endif()

target_link_libraries(Clouck PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
