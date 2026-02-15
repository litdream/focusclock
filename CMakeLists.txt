cmake_minimum_required(VERSION 3.14)
project(focusclock VERSION 2.0.0)

# Generate version.h from version.h.in
configure_file(version.h.in version.h)

set(CMAKE_CXX_STANDARD 17) # Use C++17 standard

include(FindPkgConfig)
include(GNUInstallDirs)
if(NOT PKG_CONFIG_FOUND)
  message(FATAL_ERROR "pkg-config not found!" )
endif()

# GTKmm is the C++ wrapper for the GTK UI toolkit.
pkg_check_modules(gtkmm-4.0 REQUIRED IMPORTED_TARGET gtkmm-4.0)

# Option to enable or disable Layer Shell support at compile time.
option(FOCUSCLOCK_ENABLE_LAYER_SHELL "Enable gtk4-layer-shell integration" ON)
set(FOCUSCLOCK_HAS_LAYER_SHELL 0)
if(FOCUSCLOCK_ENABLE_LAYER_SHELL)
  # gtk4-layer-shell allows GTK windows to use Wayland-specific layering protocols.
  pkg_check_modules(GTK4_LAYER_SHELL QUIET gtk4-layer-shell-0)
  if(GTK4_LAYER_SHELL_FOUND)
    set(FOCUSCLOCK_HAS_LAYER_SHELL 1)
  else()
    message(WARNING
      "gtk4-layer-shell-0 not found; building without layer-shell support")
  endif()
endif()

add_executable(${PROJECT_NAME}
  clock.cc
  main.cc
  utils.cc
)

# Allow the compiler to find the generated version.h
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_BINARY_DIR})

# Link the required libraries.
target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::gtkmm-4.0)
if(FOCUSCLOCK_HAS_LAYER_SHELL)
  target_include_directories(${PROJECT_NAME} PRIVATE
    ${GTK4_LAYER_SHELL_INCLUDE_DIRS})
  target_link_directories(${PROJECT_NAME} PRIVATE
    ${GTK4_LAYER_SHELL_LIBRARY_DIRS})
  target_link_libraries(${PROJECT_NAME} PRIVATE
    ${GTK4_LAYER_SHELL_LIBRARIES})
  target_compile_options(${PROJECT_NAME} PRIVATE
    ${GTK4_LAYER_SHELL_CFLAGS_OTHER})
endif()

# Pass a preprocessor definition to the code so it knows if Layer Shell is available.
target_compile_definitions(${PROJECT_NAME} PRIVATE
  FOCUSCLOCK_HAS_LAYER_SHELL=${FOCUSCLOCK_HAS_LAYER_SHELL})

# Define where the executable should be installed.
install(TARGETS ${PROJECT_NAME}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  COMPONENT ${PROJECT_NAME}
)

