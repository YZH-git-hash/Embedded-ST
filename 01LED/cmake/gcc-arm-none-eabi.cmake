set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR cortex-m4)

set(TOOLCHAIN_DIR
        "C:/ST/STM32CubeCLT_1.23.0/GNU-tools-for-STM32/bin")

set(CMAKE_C_COMPILER
        "${TOOLCHAIN_DIR}/arm-none-eabi-gcc.exe")

set(CMAKE_ASM_COMPILER
        "${TOOLCHAIN_DIR}/arm-none-eabi-gcc.exe")

set(CMAKE_OBJCOPY
        "${TOOLCHAIN_DIR}/arm-none-eabi-objcopy.exe"
        CACHE FILEPATH "objcopy")

set(CMAKE_SIZE
        "${TOOLCHAIN_DIR}/arm-none-eabi-size.exe"
        CACHE FILEPATH "size")

# STM32F429：Cortex-M4F + Thumb + 硬件 FPU
set(TARGET_FLAGS
        "-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard")

# 这些 _INIT 变量会在 project() 时作为初始编译参数
set(CMAKE_C_FLAGS_INIT
        "${TARGET_FLAGS} -ffunction-sections -fdata-sections -Wall -fstack-usage")

set(CMAKE_ASM_FLAGS_INIT
        "${TARGET_FLAGS} -x assembler-with-cpp")

set(CMAKE_EXE_LINKER_FLAGS_INIT
        "${TARGET_FLAGS} -Wl,--gc-sections")

# 交叉编译时不链接可执行测试程序
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
