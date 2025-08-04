cmake_minimum_required(VERSION 3.19)
project(WindowLockScreenForm)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_PREFIX_PATH "E:\\qt\\6.7.2\\mingw_64")
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(QT_VERSION 6)
set(REQUIRED_LIBS Core Gui Widgets Network)
set(REQUIRED_LIBS_QUALIFIED Qt::Core Qt::Gui Qt::Widgets Qt::Network)
#set(REQUIRED_WIN_LIBS gcc_s_dw2-1 stdc++-6 winpthread-1 )
set(REQUIRED_WIN_LIBS wtsapi32)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -D_FILE_OFFSET_BITS=64 -D_LARGEFILE_SOURCE=1 -finput-charset=UTF-8 -fexec-charset=UTF-8")

include(cmake/global.cmake)

aux_source_directory(. SOURCE_SRC)
add_executable(${PROJECT_NAME} ${SOURCE_SRC} resources.qrc
               resource.rc SingleApplication.h
)

find_package(Qt${QT_VERSION} COMPONENTS ${REQUIRED_LIBS} REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE ${REQUIRED_LIBS_QUALIFIED} ${REQUIRED_WIN_LIBS})

if (CMAKE_BUILD_TYPE MATCHES "Release")
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE ON MACOSX_BUNDLE ON)
endif ()

add_custom_command(TARGET ${PROJECT_NAME}
                   POST_BUILD
                   # COMMAND_EXPAND_LISTS
                   COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/assets"
                   COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/assets" "${CMAKE_BINARY_DIR}/assets"
                   COMMENT "copy assets ...")

if (WIN32)
    set(DEBUG_SUFFIX)
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()
    set(QT_INSTALL_PATH "${CMAKE_PREFIX_PATH}")
    if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif ()
    endif ()
    if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                           COMMAND ${CMAKE_COMMAND} -E make_directory
                           "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                           COMMAND ${CMAKE_COMMAND} -E copy
                           "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
                           "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/")
    endif ()
    foreach (QT_LIB ${REQUIRED_LIBS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                           COMMAND ${CMAKE_COMMAND} -E copy
                           "${QT_INSTALL_PATH}/bin/Qt${QT_VERSION}${QT_LIB}${DEBUG_SUFFIX}.dll"
                           "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
    endforeach (QT_LIB)
    if (CMAKE_BUILD_TYPE MATCHES "Debug")
        foreach (QT_LIB ${REQUIRED_LIBS})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                               COMMAND ${CMAKE_COMMAND} -E copy
                               "${QT_INSTALL_PATH}/bin/Qt${QT_VERSION}${QT_LIB}${DEBUG_SUFFIX}.debug"
                               "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endforeach (QT_LIB)
    endif ()
endif ()

ListToString("${REQUIRED_LIBS}" INCLUDE_PLUGINS)

if (NOT CMAKE_BUILD_TYPE MATCHES "Debug")
    install(TARGETS ${PROJECT_NAME}
            RUNTIME DESTINATION "${CMAKE_INSTALL_PREFIX}/bin")
    qt_generate_deploy_app_script(TARGET ${PROJECT_NAME}
                                  OUTPUT_SCRIPT deploy_script
                                  NO_TRANSLATIONS
                                  NO_COMPILER_RUNTIME
                                  NO_UNSUPPORTED_PLATFORM_ERROR
                                  DEPLOY_TOOL_OPTIONS "--dir ${CMAKE_INSTALL_PREFIX}/bin --release --skip-plugin-types imageformats,iconengines,generic,styles
                                  --no-opengl-sw --no-system-d3d-compiler --plugindir ${CMAKE_INSTALL_PREFIX}/bin/plugins")
    install(SCRIPT ${deploy_script} DESTINATION "${CMAKE_INSTALL_PREFIX}/bin")
    install(CODE "file (REMOVE \"${CMAKE_INSTALL_PREFIX}/bin/qt.conf\")")
    install(DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin/
            DESTINATION ${CMAKE_SOURCE_DIR}/package/packages/WindowsLockScreen/data
            # 可选：如果需要排除某些文件/目录，可以添加 EXCLUDE 模式
            # PATTERN "*.tmp" EXCLUDE
            # PATTERN "build" EXCLUDE
    )
endif ()