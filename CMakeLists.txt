cmake_minimum_required(VERSION 3.10)

project(eink VERSION 0.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

aux_source_directory(src SRC_DIR)
aux_source_directory(lib/e-Paper/Config EPAPER_CONFIG_DIR)
aux_source_directory(lib/e-Paper/e-Paper EPAPER_EPAPER_DIR)
aux_source_directory(lib/e-Paper/Fonts EPAPER_FONTS_DIR)
aux_source_directory(lib/e-Paper/GUI EPAPER_GUI_DIR)

list (REMOVE_ITEM EPAPER_CONFIG_DIR
  lib/e-Paper/Config/RPI_gpiod.c
  lib/e-Paper/Config/sysfs_software_spi.c
  lib/e-Paper/Config/sysfs_gpio.c
)

add_definitions(-DDEBUG
  -DRPI
  -DRPI_DEV
  -DUSE_LGPIO_LIB
)

add_library(e-paper_lib STATIC
  ${EPAPER_CONFIG_DIR}
  lib/e-Paper/e-Paper/EPD_3in52.c
  ${EPAPER_FONTS_DIR}
  ${EPAPER_GUI_DIR}
)

add_executable(${PROJECT_NAME}
  ${SRC_DIR}	
)

include_directories(
  ${PROJECT_SOURCE_DIR}
  inc
  lib/e-Paper/Config
  lib/e-Paper/e-Paper
  lib/e-Paper/Fonts
  lib/e-Paper/GUI
  lib/lg/inc
  lib/CLI11/inc
)

find_library(LG_LIB lgpio lib/lg/)

target_link_libraries(e-paper_lib ${LG_LIB})

# https://github.com/waveshareteam/e-Paper
target_link_libraries(${PROJECT_NAME} e-paper_lib)
# https://github.com/joan2937/lg
target_link_libraries(${PROJECT_NAME} ${LG_LIB})
# https://github.com/CLIUtils/CLI11
