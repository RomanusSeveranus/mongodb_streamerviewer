cmake_minimum_required(VERSION 3.19)
set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
project(mongodb-test LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(mongodb-test
    main.cpp

    mongodb_utils.h
    mongodb_handler.h mongodb_handler.cpp
    mongodb_utils.cpp
    mongodb_ringbuffer.h mongodb_ringbuffer.cpp
    data_receiver.h data_receiver.cpp
    mongodb_handler_worker_thread.h mongodb_handler_worker_thread.cpp

)






find_package(Qt6 REQUIRED COMPONENTS Sql)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(mongocxx REQUIRED)
find_package(bsoncxx REQUIRED)


target_link_libraries(mongodb-test
    PRIVATE
        Qt::Core
        Qt6::Sql
        mongo::mongocxx_shared
        mongo::bsoncxx_shared
)
target_link_libraries(mongodb-test PRIVATE Qt6::Core)
target_link_libraries(mongodb-test PRIVATE Qt6::Core)
target_link_libraries(mongodb-test PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS mongodb-test
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
