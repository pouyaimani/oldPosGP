message("####################################")
message("      build for " ${PLATFORM} " device")
message("####################################")

include_directories( 
        ./src/app
        ./src/app/lib
        ./src/app/lib/dev
        ./src/app/lib/disp
        ./src/app/lib/trans
        ./src/app/lib/transmit
        ./src/app/lib/utils
        ./src/app/lv_i18n
        ./src/libsdk/inc/
        ./src/libsdk/src/
        ./src/libsdk/libsdkemv/emvlibsrc/dllemv/
        ./src/libsdk/libsdkemv/emvlibsrc/dllemvv20/inc/
        ./src/libsdk/libsdkemv/emvlibsrc/dllemvv20/src/
        ./src/lvgl
        ./src/platform/rtos/lv_port
        ./src/platform/rtos/ddi
        ./src/platform/rtos/
        ./tests/trenditcunitlib/Headers
)

aux_source_directory(./src/app/ PROJ_SRC)
aux_source_directory(./src/examples/ PROJ_SRC)
aux_source_directory(./src/app/lib/dev PROJ_SRC)
aux_source_directory(./src/app/lib/disp PROJ_SRC)
aux_source_directory(./src/app/lib/trans PROJ_SRC)
aux_source_directory(./src/app/lib/transmit PROJ_SRC)
aux_source_directory(./src/app/lib/utils PROJ_SRC)
aux_source_directory(./src/app/lv_i18n PROJ_SRC)
aux_source_directory(./src/platform/rtos/ PROJ_SRC)
aux_source_directory(./src/platform/rtos/lv_port/ PROJ_SRC)

#--c99 --gnu -c --cpu Cortex-M0 -D__MICROLIB -O3 -Otime --apcs=interwork --split_sections 
#-D__UVISION_VERSION="526" -DYC3122_x -D__USE_YC_M0__ -DTRENDIT_CORE -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE
#-o .\Objects\*.o --depend .\Objects\*.d
#C/C++
unset(CMAKE_C_FLAGS)
set(CMAKE_C_FLAGS "--c99 --gnu -c --cpu Cortex-M0 -W -O2 -Ospace --apcs=interwork --split_sections -D__UVISION_VERSION=\"526\" --no-multibyte-chars")

add_compile_definitions(D__MICROLIB LV_CONF_INCLUDE_SIMPLE LV_LVGL_H_INCLUDE_SIMPLE POS_PLATFORM_RTOS)

# --cpu Cortex-M0 --apcs=interwork --pd "__MICROLIB SETA 1" 
# -I .\RTE\_core_mdk 
# -I D:\Keil_v5\ARM\PACK\YICHIP\YC3122\1.0.4\Libraries\CMSIS\Device\YICHIP\YC3122\Include 
# -I D:\Keil_v5\ARM\CMSIS\Include 
# --pd "__UVISION_VERSION SETA 526" --pd "YC3122_x SETA 1" --list ".\Listings\*.lst" --xref -o "*.o" --depend "*.d" 
#Asm
unset(CMAKE_ASM_FLAGS)
set(CMAKE_ASM_FLAGS "--cpu Cortex-M0 --apcs=interwork --pd \"__MICROLIB SETA 1\"")

# --cpu Cortex-M0 *.o 
# --library_type=microlib --nodebug --strict --scatter ".\Objects\core.sct" 
# --summary_stderr --info summarysizes --map --xref --callgraph --symbols 
# --info sizes --info totals --info unused --info veneers 
#  --list ".\Listings\core.map" 
# -o .\Objects\core.axf 
#Linker
set(SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/rtos/t3rapp.sct")
unset(CMAKE_EXE_LINKER_FLAGS)
set(CMAKE_EXE_LINKER_FLAGS "--cpu Cortex-M0 --nodebug --strict --scatter ${SCATTER} 
--summary_stderr --info summarysizes --map  --info totals --info veneers 
-o core.axf")

#tests
aux_source_directory(./tests/sdktest TESTS_SRC)
aux_source_directory(./tests/trenditcunitlib/Sources/Automated TESTS_SRC)
aux_source_directory(./tests/trenditcunitlib/Sources/Basic TESTS_SRC)
aux_source_directory(./tests/trenditcunitlib/Sources/Console TESTS_SRC)
aux_source_directory(./tests/trenditcunitlib/Sources/Framework TESTS_SRC)

#lvgl
option(BUILD_LVGL_MODULE "Build the lvgl module" ON)
if(BUILD_LVGL_MODULE)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src/lvgl)
endif()

#apapp.bin
# add_executable(${PROJECT_NAME} ${PROJ_SRC} ${TESTS_SRC})
add_executable(${PROJECT_NAME} ${PROJ_SRC})

#link lib
target_link_libraries(${PROJECT_NAME}
${CMAKE_CURRENT_SOURCE_DIR}/src/platform/rtos/lib/EMVL2.lib
${CMAKE_CURRENT_SOURCE_DIR}/src/platform/rtos/lib/libtrenditsdk.a
${CMAKE_CURRENT_SOURCE_DIR}/src/platform/rtos/lib/liblvgl.a
)

if(BUILD_LVGL_MODULE)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${FROMELF} --bin --output=${PROJECT_NAME} ${PROJECT_NAME}.elf 
        # COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_BINARY_DIR}/lib/liblvgl.a ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/rtos/lib 
        )
else()
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${FROMELF} --bin --output=${PROJECT_NAME} ${PROJECT_NAME}.elf 
        )
endif()