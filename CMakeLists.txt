cmake_minimum_required(VERSION 3.20)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)

# Поиск библиотеки
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(Calculator WIN32 main.cpp mainwindow.cpp)

# Привязка библиотек к исполняемому файлу
target_link_libraries(Calculator ${wxWidgets_LIBRARIES})