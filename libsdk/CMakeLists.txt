cmake_minimum_required(VERSION 3.5.1)

set(CMAKE_SYSTEM_NAME Linux)

if(PLATFORM STREQUAL "linux")
    set(CMAKE_SYSTEM_NAME "Linux")
    set(CMAKE_C_COMPILER "aarch64-linux-gnu-gcc.exe")
    set(CMAKE_CXX_COMPILER "aarch64-linux-gnu-g++.exe")

    set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -O2 -s -w")

elseif(PLATFORM STREQUAL "rtos")
    set(CMAKE_SYSTEM_NAME "Generic")
    set(CMAKE_C_COMPILER "armcc.exe")
    set(CMAKE_ASM_COMPILER "armasm.exe")
    set(CMAKE_C_LINK_EXECUTABLE "armlink.exe")

    set(CMAKE_C_FLAGS "--c99 --gnu -c --cpu Cortex-M0 -W -O2 -Ospace --apcs=interwork --split_sections -D__UVISION_VERSION=\"526\" --no-multibyte-chars")
else()
    message(SEND_ERROR "use -DPLATFORM=<linux|rtos> to specify platform")
endif()


set(CMAKE_BUILD_TYPE "release")

project(trenditsdk)

if(PLATFORM STREQUAL "linux")

    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../platform/linux/lib)
    add_compile_definitions(POS_PLATFORM_LINUX)
    set(COMPILESOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../platform/linux/compilesource)
    include_directories(
            ./inc/
            ./src/
            ./libsdkemv/emvlibsrc/dllemv/
            ./libsdkemv/emvlibsrc/dllemvv20/inc/
            ./libsdkemv/emvlibsrc/dllemvv20/src/
            ${COMPILESOURCE_DIR}/staging/usr/include/directfb
            ${COMPILESOURCE_DIR}/staging/usr/include/directfb-internal
            ${COMPILESOURCE_DIR}/staging/usr/include/json-c
            ${COMPILESOURCE_DIR}/trenditmiddlewaresdklib/middlewareddi
    )

else()

    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../platform/rtos/lib)
    add_compile_definitions(POS_PLATFORM_RTOS)
    include_directories(
        ./inc/
        ./src/
        ./libsdkemv/emvlibsrc/dllemv/
        ./libsdkemv/emvlibsrc/dllemvv20/inc/
        ./libsdkemv/emvlibsrc/dllemvv20/src/
        ../platform/rtos/ddi
        ../platform/rtos/
        )

endif()

aux_source_directory(./src SDK_SRC)
add_library(${PROJECT_NAME} ${SDK_SRC})
