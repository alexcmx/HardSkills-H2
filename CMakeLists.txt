cmake_minimum_required(VERSION 3.20)
project(stm32f303_baremetal LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMSIS_CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/cmsis-core")
set(CMSIS_DEVICE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/cmsis-device-f3")
set(HAL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/stm32f3xx-hal-driver")
set(DEVICE_STARTUP "${CMSIS_DEVICE_DIR}/Source/Templates/gcc/startup_stm32f303xe.s")

foreach(required_file
    "${CMSIS_CORE_DIR}/CMSIS/Core/Include/core_cm4.h"
    "${CMSIS_DEVICE_DIR}/Include/stm32f303xe.h"
    "${CMSIS_DEVICE_DIR}/Source/Templates/system_stm32f3xx.c"
    "${DEVICE_STARTUP}"
    "${HAL_DIR}/Src/stm32f3xx_hal.c"
    "${HAL_DIR}/Src/stm32f3xx_hal_gpio.c"
    "${HAL_DIR}/Src/stm32f3xx_hal_rcc.c"
    "${HAL_DIR}/Src/stm32f3xx_hal_rcc_ex.c"
    "${HAL_DIR}/Src/stm32f3xx_hal_cortex.c")
    if(NOT EXISTS "${required_file}")
        message(FATAL_ERROR "Missing ${required_file}. Populate external/cmsis-core, external/cmsis-device-f3 and external/stm32f3xx-hal-driver with the official dependencies.")
    endif()
endforeach()

add_executable(${PROJECT_NAME}
    src/main.c
    src/startup.c
    ${DEVICE_STARTUP}
    ${CMSIS_DEVICE_DIR}/Source/Templates/system_stm32f3xx.c
    ${HAL_DIR}/Src/stm32f3xx_hal.c
    ${HAL_DIR}/Src/stm32f3xx_hal_cortex.c
    ${HAL_DIR}/Src/stm32f3xx_hal_dma.c
    ${HAL_DIR}/Src/stm32f3xx_hal_gpio.c
    ${HAL_DIR}/Src/stm32f3xx_hal_uart.c
    ${HAL_DIR}/Src/stm32f3xx_hal_uart_ex.c
    ${HAL_DIR}/Src/stm32f3xx_hal_rcc.c
    ${HAL_DIR}/Src/stm32f3xx_hal_rcc_ex.c
)

# Custom folders
target_sources(${PROJECT_NAME} PRIVATE src/ring_buffer/ring_buffer.c)
target_sources(${PROJECT_NAME} PRIVATE src/common/critical_sec.c)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/ring_buffer)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/common)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX .elf)
target_compile_definitions(${PROJECT_NAME} PRIVATE USE_HAL_DRIVER STM32F303xE)
target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${CMSIS_CORE_DIR}/CMSIS/Core/Include
    ${CMSIS_DEVICE_DIR}/Include
    ${HAL_DIR}/Inc
)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -ffunction-sections -fdata-sections)
target_link_options(${PROJECT_NAME} PRIVATE
    -T${CMAKE_CURRENT_SOURCE_DIR}/stm32f303re.ld
    -nostartfiles
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map
)
set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/stm32f303re.ld)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    VERBATIM
)
