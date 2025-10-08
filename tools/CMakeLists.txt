# 添加 disasm 静态库源文件
set(LIBDISASM_SOURCES
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_implicit.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_insn.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_invariant.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_modrm.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_opcode_tables.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_operand.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_reg.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/ia32_settings.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_disasm.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_format.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_imm.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_insn.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_misc.c
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm/x86_operand_list.c
)

# 创建 disasm 静态库
add_library(disasm STATIC ${LIBDISASM_SOURCES})
target_include_directories(disasm PRIVATE ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/third_party/libdisasm)
target_compile_options(disasm PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wno-write-strings -fpermissive>
    $<$<COMPILE_LANGUAGE:C>:-Wall -Wno-write-strings>
)

# 添加 dump_syms 工具的源文件
set(DUMP_SYMS_SOURCES
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/bytereader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/dwarf2diehandler.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/dwarf2reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/elf_reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_cfi_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_cu_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_line_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_range_list_handler.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/language.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/path_helper.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/stabs_reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/stabs_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/crc32.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/dump_symbols.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/elf_symbols_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/elfutils.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/file_id.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/linux_libc_support.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/memory_mapped_file.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/safe_readlink.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/tools/linux/dump_syms/dump_syms.cc
)

# 构建 dump_syms 工具
add_executable(dump_syms ${DUMP_SYMS_SOURCES})
target_compile_options(dump_syms PRIVATE -Wall -Wno-write-strings -fpermissive)
target_link_libraries(dump_syms PRIVATE pthread)

# 添加 minidump_stackwalk 工具的源文件
set(MINIDUMP_STACKWALK_SOURCES
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/basic_code_modules.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/basic_source_line_resolver.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/call_stack.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/cfi_frame_info.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/disassembler_x86.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/dump_context.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/dump_object.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/logging.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/minidump.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/minidump_processor.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/minidump_stackwalk.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/pathname_stripper.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/process_state.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalk_common.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_amd64.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_x86.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/tokenize.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/convert_UTF.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/string_conversion.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/guid_creator.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/path_helper.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/source_line_resolver_base.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stack_frame_symbolizer.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/simple_symbol_supplier.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_arm.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_arm64.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_mips.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_ppc.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_ppc64.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_sparc.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/exploitability.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/exploitability_linux.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/symbolic_constants_win.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/convert_old_arm64_context.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/memory_mapped_file.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/safe_readlink.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/file_id.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/elfutils.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/linux_libc_support.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/guid_creator.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/breakpad_getcontext.S
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/dump_symbols.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/elf_symbols_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/linux/crc32.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/bytereader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/dwarf2diehandler.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/dwarf2reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf/elf_reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_cfi_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_cu_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_line_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/dwarf_range_list_handler.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/language.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/stabs_reader.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/common/stabs_to_module.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/proc_maps_linux.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/exploitability_win.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/stackwalker_address_list.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/microdump.cc
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src/processor/microdump_processor.cc
)

# 构建 minidump_stackwalk 工具
add_executable(minidump_stackwalk ${MINIDUMP_STACKWALK_SOURCES})
target_compile_options(minidump_stackwalk PRIVATE -Wall -Wno-write-strings -fpermissive)
target_include_directories(minidump_stackwalk PRIVATE 
    ${CMAKE_SOURCE_DIR}/src/third_party/breakpad/src
)
target_link_libraries(minidump_stackwalk PRIVATE pthread disasm)

install(TARGETS minidump_stackwalk dump_syms
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}) 