# 作为独立项目
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.10)
    project(simple_crash)
    
    # 添加临时安装目录到 CMAKE_PREFIX_PATH
    list(APPEND CMAKE_PREFIX_PATH "/tmp/breakpadeasy_install")
    
    find_package(BreakpadEasy QUIET)
    if(NOT BreakpadEasy_FOUND)
        message(FATAL_ERROR 
            "BreakpadEasy package not found. Please:\n"
            "1. Build and install BreakpadEasy first:\n"
            "   cd /path/to/breakpadeasy\n"
            "   mkdir build && cd build\n"
            "   cmake -DCMAKE_INSTALL_PREFIX=/tmp/breakpadeasy_install ..\n"
            "   make -j$(nproc)\n"
            "   make install\n"
            "2. Then run this example from its build directory"
        )
    endif()
endif()

add_executable(simple_crash main.cpp)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    # 独立项目模式
    target_link_libraries(simple_crash PRIVATE BreakpadEasy::breakpadeasy)
    target_include_directories(simple_crash PRIVATE ${BREAKPADEASY_INCLUDE_DIRS})
else()
    # 子项目模式
    target_include_directories(simple_crash PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(simple_crash PRIVATE breakpadeasy)
endif()

set_target_properties(simple_crash PROPERTIES
    COMPILE_FLAGS "-g"
    LINK_FLAGS "-g"
)

# 查找 dump_syms 工具
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    find_program(BREAKPAD_DUMP_SYMS dump_syms
        PATHS ${CMAKE_PREFIX_PATH}
        PATH_SUFFIXES bin
        NO_DEFAULT_PATH
        REQUIRED
    )
else()
    set(BREAKPAD_DUMP_SYMS ${CMAKE_BINARY_DIR}/tools/dump_syms)
endif()

# 添加生成符号文件的命令
add_custom_command(
    TARGET simple_crash
    POST_BUILD
    # 创建符号目录
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/symbols
    # 复制一份带调试信息的可执行文件
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:simple_crash> ${CMAKE_CURRENT_BINARY_DIR}/simple_crash.debug
    # 使用dump_syms生成符号文件
    COMMAND ${BREAKPAD_DUMP_SYMS} ${CMAKE_CURRENT_BINARY_DIR}/simple_crash.debug > ${CMAKE_CURRENT_BINARY_DIR}/simple_crash.sym
    # 提取模块ID以创建正确的符号目录结构
    COMMAND bash -c "head -1 ${CMAKE_CURRENT_BINARY_DIR}/simple_crash.sym | cut -d' ' -f4 > ${CMAKE_CURRENT_BINARY_DIR}/module_id.txt"
    COMMAND bash -c "mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/symbols/simple_crash/`cat ${CMAKE_CURRENT_BINARY_DIR}/module_id.txt`"
    COMMAND bash -c "cp ${CMAKE_CURRENT_BINARY_DIR}/simple_crash.sym ${CMAKE_CURRENT_BINARY_DIR}/symbols/simple_crash/`cat ${CMAKE_CURRENT_BINARY_DIR}/module_id.txt`/"
    # 使用strip命令从最终可执行文件中移除调试信息
    COMMAND strip --strip-debug --strip-unneeded $<TARGET_FILE:simple_crash>
    # 输出成功信息
    COMMAND ${CMAKE_COMMAND} -E echo "Symbol file generated and debug info stripped from executable"
    COMMENT "Generating symbol file and stripping debug info"
    VERBATIM
)