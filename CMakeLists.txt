cmake_minimum_required(VERSION 3.22)
project(breakpadeasy VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 启用汇编器支持
enable_language(ASM)

# 添加预处理器定义
add_definitions(-DHAVE_A_OUT_H)
add_definitions(-DHAVE_PWD_H)
add_definitions(-DHAVE_GETCONTEXT)
add_definitions(-DNO_WINDOWS_SUPPORT)

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/client/linux/minidump_writer
)

# 添加Linux平台的核心源文件
set(BREAKPAD_LIB_SOURCES
    src/crash_handler.cpp
    # Breakpad 源文件
    src/third_party/breakpad/src/client/linux/crash_generation/crash_generation_client.cc
    src/third_party/breakpad/src/client/linux/dump_writer_common/thread_info.cc
    src/third_party/breakpad/src/client/linux/dump_writer_common/ucontext_reader.cc
    src/third_party/breakpad/src/client/linux/handler/exception_handler.cc
    src/third_party/breakpad/src/client/linux/handler/minidump_descriptor.cc
    src/third_party/breakpad/src/client/linux/log/log.cc
    src/third_party/breakpad/src/client/linux/microdump_writer/microdump_writer.cc
    src/third_party/breakpad/src/client/linux/minidump_writer/linux_dumper.cc
    src/third_party/breakpad/src/client/linux/minidump_writer/linux_ptrace_dumper.cc
    src/third_party/breakpad/src/client/linux/minidump_writer/minidump_writer.cc
    src/third_party/breakpad/src/client/minidump_file_writer.cc
    src/third_party/breakpad/src/common/linux/elfutils.cc
    src/third_party/breakpad/src/common/linux/file_id.cc
    src/third_party/breakpad/src/common/linux/guid_creator.cc
    src/third_party/breakpad/src/common/linux/linux_libc_support.cc
    src/third_party/breakpad/src/common/linux/memory_mapped_file.cc
    src/third_party/breakpad/src/common/linux/safe_readlink.cc
    src/third_party/breakpad/src/common/string_conversion.cc
    src/third_party/breakpad/src/common/convert_UTF.cc
    src/third_party/breakpad/src/common/path_helper.cc
    src/third_party/breakpad/src/common/module.cc
    src/third_party/breakpad/src/common/dwarf/bytereader.cc
    src/third_party/breakpad/src/common/dwarf/dwarf2diehandler.cc
    src/third_party/breakpad/src/common/dwarf/dwarf2reader.cc
    src/third_party/breakpad/src/common/dwarf/elf_reader.cc
    src/third_party/breakpad/src/common/dwarf_cfi_to_module.cc
    src/third_party/breakpad/src/common/dwarf_cu_to_module.cc
    src/third_party/breakpad/src/common/dwarf_line_to_module.cc
    src/third_party/breakpad/src/common/dwarf_range_list_handler.cc
    src/third_party/breakpad/src/common/language.cc
    src/third_party/breakpad/src/common/stabs_reader.cc
    src/third_party/breakpad/src/common/stabs_to_module.cc
    src/third_party/breakpad/src/common/linux/crc32.cc
    src/third_party/breakpad/src/common/linux/dump_symbols.cc
    src/third_party/breakpad/src/common/linux/elf_symbols_to_module.cc
    src/third_party/breakpad/src/client/linux/minidump_writer/pe_file.cc
)

# 定义包含汇编文件的列表
set(ASM_SOURCES
    "src/third_party/breakpad/src/common/linux/breakpad_getcontext.S"
)

# 排除测试相关的源文件
file(GLOB_RECURSE TEST_SOURCES 
    "src/third_party/breakpad/src/**/*unittest*.cc"
    "src/third_party/breakpad/src/**/*_test*.cc"
    "src/third_party/breakpad/src/**/*test*.cc"
    "src/third_party/breakpad/src/**/tests/**/*.cc"
    "src/third_party/breakpad/src/**/crash_generator.cc"
)
list(REMOVE_ITEM BREAKPAD_LIB_SOURCES ${TEST_SOURCES})

add_library(breakpadeasy SHARED ${BREAKPAD_LIB_SOURCES} ${ASM_SOURCES})
set_target_properties(breakpadeasy PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    PUBLIC_HEADER "include/breakpadeasy/crash_handler.h"
    OUTPUT_NAME breakpadeasy
    COMPILE_FLAGS "-g"
    LINK_FLAGS "-g"
)

target_compile_options(breakpadeasy PRIVATE -Wall -Wno-write-strings -fpermissive)

target_link_libraries(breakpadeasy PRIVATE pthread)

# 添加生成符号文件的命令
add_custom_command(
    TARGET breakpadeasy
    POST_BUILD
    # 创建符号目录
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/symbols
    # 复制一份带调试信息的可执行文件
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:breakpadeasy> ${CMAKE_BINARY_DIR}/breakpadeasy.debug
    # 使用dump_syms生成符号文件
    COMMAND ${CMAKE_BINARY_DIR}/tools/dump_syms ${CMAKE_BINARY_DIR}/breakpadeasy.debug > ${CMAKE_BINARY_DIR}/breakpadeasy.sym
    # 提取模块ID以创建正确的符号目录结构
    COMMAND bash -c "head -1 ${CMAKE_BINARY_DIR}/breakpadeasy.sym | cut -d' ' -f4 > ${CMAKE_BINARY_DIR}/module_id.txt"
    COMMAND bash -c "mkdir -p ${CMAKE_BINARY_DIR}/symbols/breakpadeasy/`cat ${CMAKE_BINARY_DIR}/module_id.txt`"
    COMMAND bash -c "cp ${CMAKE_BINARY_DIR}/breakpadeasy.sym ${CMAKE_BINARY_DIR}/symbols/breakpadeasy/`cat ${CMAKE_BINARY_DIR}/module_id.txt`/"
    # 使用strip命令从最终可执行文件中移除调试信息
    COMMAND strip --strip-debug --strip-unneeded $<TARGET_FILE:breakpadeasy>
    # 输出成功信息
    COMMAND ${CMAKE_COMMAND} -E echo "Symbol file generated and debug info stripped from library"
    COMMENT "Generating symbol file and stripping debug info"
    VERBATIM
)

include(GNUInstallDirs)

install(TARGETS breakpadeasy
    EXPORT BreakpadEasyTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/breakpadeasy
)

install(EXPORT BreakpadEasyTargets
    FILE BreakpadEasyTargets.cmake
    NAMESPACE BreakpadEasy::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BreakpadEasy
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/BreakpadEasyConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BreakpadEasyConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/BreakpadEasyConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BreakpadEasy
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/BreakpadEasyConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/BreakpadEasyConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/BreakpadEasy
)

option(BUILD_TOOLS "Build breakpad tools" ON)
if(BUILD_TOOLS)
    add_subdirectory(tools)
endif()

option(BUILD_EXAMPLES "Build examples" OFF)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()