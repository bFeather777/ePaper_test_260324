cmake_minimum_required(VERSION 3.13)

# 解決 Mac 誤判為原生程式的問題 (必須放在 project 之前)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)


# 設定 SDK 路徑
set(PICO_SDK_PATH "/Users/leorio0828/pico-sdk")

# 引導 Pico SDK
set(PICO_PLATFORM rp2350)



set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# 初始化 SDK
include(pico_sdk_import.cmake)


# 宣告專案
project(ePaper_test_ver1 C CXX ASM)

pico_sdk_init()

# 建立執行檔
add_executable(ePaper_test_ver1 
    main.cpp
    Pico_CapTouch_ePaper/c/lib/Config/DEV_Config.c
    Pico_CapTouch_ePaper/c/lib/GUI/GUI_Paint.c
    Pico_CapTouch_ePaper/c/lib/e-Paper/EPD_2in9_V2.c
    #Pico_CapTouch_ePaper/c/lib/GUI/GUI_Cache.c  
    Pico_CapTouch_ePaper/c/lib/Fonts/font8.c
    Pico_CapTouch_ePaper/c/lib/Fonts/font12.c
    Pico_CapTouch_ePaper/c/lib/Fonts/font16.c
    Pico_CapTouch_ePaper/c/lib/Fonts/font20.c
    Pico_CapTouch_ePaper/c/lib/Fonts/font24.c
)

target_include_directories(ePaper_test_ver1 PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Pico_CapTouch_ePaper/c/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/Pico_CapTouch_ePaper/c/lib/Config
    ${CMAKE_CURRENT_SOURCE_DIR}/Pico_CapTouch_ePaper/c/lib/GUI
    ${CMAKE_CURRENT_SOURCE_DIR}/Pico_CapTouch_ePaper/c/lib/Driver
    ${CMAKE_CURRENT_SOURCE_DIR}/Pico_CapTouch_ePaper/c/lib/e-Paper/)

# 連結標準函式庫 (這樣 #include "pico/stdlib.h" 才不會報錯)
target_link_libraries(ePaper_test_ver1
    pico_stdlib 
    hardware_spi 
    hardware_i2c
    hardware_gpio 
    hardware_pwm
)

# 加入這行，強迫 CMake 把編譯參數導出給 VS Code 看
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 你的專案名稱如果是 ePaper_test_ver1
pico_enable_stdio_usb(ePaper_test_ver1 1)
pico_enable_stdio_uart(ePaper_test_ver1 0)

# 產生燒錄用的 .uf2 檔案
pico_add_extra_outputs(ePaper_test_ver1) 