cmake_minimum_required(VERSION 3.12.4)

set(CMAKE_SYSTEM_NAME "Generic")
# set(CMAKE_C_COMPILER "armcc.exe")
# set(CMAKE_CXX_COMPILER "armcc.exe")
# set(CMAKE_ASM_COMPILER "armasm.exe")
# set(CMAKE_C_LINK_EXECUTABLE "armlink.exe")

set(CMAKE_C_COMPILER "C:/Tools/ARMCT5.01/94/bin/armcc.exe")
set(CMAKE_CXX_COMPILER "C:/Tools/ARMCT5.01/94/bin/armcc.exe")
set(CMAKE_ASM_COMPILER "C:/Tools/ARMCT5.01/94/bin/armasm.exe")
set(CMAKE_C_LINK_EXECUTABLE "C:/Tools/ARMCT5.01/94/bin/armlink.exe")
SET(FROMELF "C:/Tools/ARMCT5.01/94/bin/fromelf.exe")

project(lvgl.bin)

message("####################################")
message("      build for " ${PROJECT_NAME})
message("####################################")

# include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/src PROJ_SRC)

#--c99 --gnu -c --cpu Cortex-M0 -D__MICROLIB -O3 -Otime --apcs=interwork --split_sections 
#-D__UVISION_VERSION="526" -DYC3122_x -D__USE_YC_M0__ -DTRENDIT_CORE -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE
#-o .\Objects\*.o --depend .\Objects\*.d
#C/C++
unset(CMAKE_C_FLAGS)
set(CMAKE_C_FLAGS "--c99 --gnu -c --cpu Cortex-M0 -W -O2 --apcs=interwork --split_sections -D__UVISION_VERSION=\"526\" ")

add_compile_definitions(LV_LVGL_H_INCLUDE_SIMPLE)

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
set(SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/lvgl.sct")
unset(CMAKE_EXE_LINKER_FLAGS)
set(CMAKE_EXE_LINKER_FLAGS "--cpu Cortex-M0 --nodebug --strict --scatter ${SCATTER} 
--summary_stderr --info summarysizes --map --xref --callgraph --symbols 
--info sizes --info totals --info unused --info veneers 
-o core.axf")

add_executable(${PROJECT_NAME} ${PROJ_SRC})

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${FROMELF} --bin --output=${PROJECT_NAME} ${PROJECT_NAME}.elf
        #COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_NAME} E:/downloadtool_apapp/YC3122_POS/${PROJECT_NAME}
        COMMAND echo "fromelf.exe --bin --output=${PROJECT_NAME} ${PROJECT_NAME}.elf"
        #COMMAND echo "copy ${PROJECT_NAME} E:/downloadtool_apapp/YC3122_POS/${PROJECT_NAME}"
        )

