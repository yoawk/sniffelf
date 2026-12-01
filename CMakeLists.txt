cmake_minimum_required(VERSION 3.23)

project(sniffelf
	DESCRIPTION "A mini readelf clone written in C"
	LANGUAGES C
)

# Default build type is debug
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

add_executable(sniffelf)

# C extensions are required
set_target_properties(sniffelf
	PROPERTIES
		C_STANDARD 17
		C_EXTENSIONS ON
)

target_compile_options(sniffelf
	PRIVATE
		-Wall
		-Wextra
		-Wconversion
		-Wshadow
)

# Sanitization option
option(SNIFFELF_SANITIZE "Build with ASan and UBSan" OFF)
if(SNIFFELF_SANITIZE)
	target_compile_options(sniffelf PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
	target_link_options(sniffelf PRIVATE -fsanitize=address,undefined)
endif()

target_sources(sniffelf
	PRIVATE
		src/sniffelf.c
		src/parse_options.c
)

target_sources(sniffelf
	PRIVATE
	FILE_SET HEADERS
	BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
	FILES
		include/parse_options.h
)

