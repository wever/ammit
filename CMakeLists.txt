cmake_minimum_required(VERSION 3.16)

# set the project name and version
project(Ammit VERSION 0.1 LANGUAGES CXX)

#set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/")

set(CMAKE_COLOR_MAKEFILE ON)
set(CMAKE_VERBOSE_MAKEFILE OFF)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_MACOSX_RPATH ON)


set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Sql Charts LinguistTools DataVisualization)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Add a compiler flag
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall")

# Make this a GUI application on Windows
if(WIN32)
  set(CMAKE_WIN32_EXECUTABLE ON)
endif()

# QtCreator supports the following variables for Android, which are identical to qmake Android variables.
# Check http://doc.qt.io/qt-5/deployment-android.html for more information.
# They need to be set before the find_package(Qt5 ...) call.

#if(ANDROID)
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
#    if (ANDROID_ABI STREQUAL "armeabi-v7a")
#        set(ANDROID_EXTRA_LIBS
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libcrypto.so
#            ${CMAKE_CURRENT_SOURCE_DIR}/path/to/libssl.so)
#    endif()
#endif()

#find_package(Qt6 COMPONENTS Widgets Core Sql Charts LinguistTools DataVisualization REQUIRED)

include(SourceFiles.cmake)

message(STATUS "foo include dir: ${foo_INCLUDE}")

set(QT_LIBRARIES Qt::Widgets Qt::Core Qt::Sql Qt::Charts Qt::DataVisualization Qt::Sql)
qt_add_executable(${CMAKE_PROJECT_NAME} ${ammit_SOURCES} ${ammit_HEADERS} ${ammit_RESOURCES})



target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE ${QT_LIBRARIES})

#qt_add_lupdate(${CMAKE_PROJECT_NAME}
                      #TS_FILES ${TS_FILES})
