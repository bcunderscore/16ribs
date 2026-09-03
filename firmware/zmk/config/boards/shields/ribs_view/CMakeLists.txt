# Copyright (c) 2026 Bryce Campbell
# SPDX-License-Identifier: MIT

if(CONFIG_ZMK_DISPLAY AND CONFIG_RIBS_VIEW_WIDGET)
  zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
  zephyr_library_sources(custom_status_screen.c)
  zephyr_library_sources(widgets/status.c)
  zephyr_library_sources(widgets/util.c)
  zephyr_library_sources(widgets/bolt.c)
endif()
