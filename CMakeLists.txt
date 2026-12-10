cmake_minimum_required(VERSION 3.20)

# 1. Project Configuration
project(stm32l4_autosar LANGUAGES C ASM)

# Write build/compile_commands.json for clangd (editor uses the real flags)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# 3. Target MCU Compile Flags
set(MCU_FLAGS
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
)

set(COMMON_FLAGS
    ${MCU_FLAGS}
    -Wall
    -fdata-sections
    -ffunction-sections
)

# Apply Debug/Release Optimization equivalent to your Makefile
set(CMAKE_C_FLAGS_DEBUG "-O0 -g" CACHE STRING "" FORCE)
set(CMAKE_ASM_FLAGS_DEBUG "-O0 -g" CACHE STRING "" FORCE)

# 4. Define the Executable and Sources
add_executable(${PROJECT_NAME}.elf
    # C Sources
    src/main.c
    src/system_stm32l4xx.c
    src/sysmem.c
    src/syscalls.c
    src/timer.c
    src/Config/Port_Cfg.c
    src/ECUAL/IoHwAb.c
    src/MCAL/Dio.c
    src/MCAL/Port.c
    src/MCAL/Uart.c
    src/RTE/Rte_Start.c
    src/RTE/Rte.c
    src/SWC/Swc_Blinker.c
    src/SWC/Swc_Msg.c
    src/SWC/Swc_Switch.c
    src/MCAL/Fls.c
    src/Services/NvM.c
    src/Services/BswM.c
    src/Services/EcuM.c
    src/Services/Log.c
    src/Config/NvM_Cfg.c
    src/Config/BswM_Cfg.c
    src/Config/Uart_Cfg.c
    # Assembly Sources
    src/startup_stm32l475xx.s
    src/tx_initialize_low_level.S
)

# 5. Include Directories
target_include_directories(${PROJECT_NAME}.elf PRIVATE
    src
    src/drivers/CMSIS/Device/ST/STM32L4xx/Include
    src/drivers/CMSIS/Core/Include
    src/Common
    src/Config
    src/ECUAL
    src/MCAL
    src/RTE
    src/SWC
    src/Services
    src/threadx/common/inc
    src/threadx/app
    src/threadx/ports/cortex_m4/gnu/inc
)

# 6. Preprocessor Definitions
target_compile_definitions(${PROJECT_NAME}.elf PRIVATE STM32L475xx)

# Apply common flags
target_compile_options(${PROJECT_NAME}.elf PRIVATE ${COMMON_FLAGS})

# 7. Linker Configurations
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/STM32L475XX_FLASH.ld)
set(THREADX_LIB ${CMAKE_CURRENT_SOURCE_DIR}/src/threadx/build/libthreadx.a)

target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -specs=nano.specs
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map,--cref
    -Wl,--gc-sections
)

# Link Precompiled ThreadX static library along with standard C and math math libraries
target_link_libraries(${PROJECT_NAME}.elf PRIVATE
    ${THREADX_LIB}
    -lm
)

# 8. Post-Build Commands: Hex, Bin, and Size Report
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}.elf
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary -S ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
    COMMENT "Generating .hex, .bin, and computing text/data sizes..."
)

# 9. Flash target using OpenOCD
add_custom_target(flash
    COMMAND openocd -f interface/stlink.cfg -f target/stm32l4x.cfg -c "program ${PROJECT_NAME}.bin verify reset exit 0x08000000"
    DEPENDS ${PROJECT_NAME}.elf
    COMMENT "Flashing target device..."
)


