project(libsystem_asl)

add_definitions(
	-DPRIVATE
)

add_compile_options(
	-Wno-error=int-conversion
)

# The ppc slice has no libdispatch, Blocks, XPC or os_log: asl_fd.c (asl_log_descriptor) and asl_mt_shim.c are not part of it
set(asl_ppc_sources
	src/asl.c
	src/asl_client.c
	src/asl_core.c
	src/asl_file.c
	src/asl_legacy1.c
	src/asl_msg.c
	src/asl_msg_list.c
	src/asl_object.c
	src/asl_store.c
	src/asl_string.c
	src/asl_util.c
	src/syslog.c
	${asl_ipc_ppc_user_source}
)

# mig() sets this in its own directory, where the file is not compiled: without it, the stubs do not convert the replies
if (DARLING_PPC)
	set_property(SOURCE ${asl_ipc_ppc_user_source} APPEND_STRING PROPERTY PPC_COMPILE_FLAGS " -D__NDR_convert__=1")
endif ()

set(DYLIB_INSTALL_NAME "/usr/lib/system/libsystem_asl.dylib")
add_circular(system_asl FAT PPC PPC_STRICT
	PPC_SOURCES ${asl_ppc_sources}
	PPC_SIBLINGS system_c system_kernel platform system_malloc system_pthread system_dyld system_info system_notify launch
	SOURCES
		src/asl.c
		src/asl_client.c
		src/asl_core.c
		src/asl_fd.c
		src/asl_file.c
		src/asl_legacy1.c
		src/asl_msg.c
		src/asl_msg_list.c
		src/asl_mt_shim.c
		src/asl_object.c
		src/asl_store.c
		src/asl_string.c
		src/asl_util.c
		src/syslog.c
	OBJECTS
		$<TARGET_OBJECTS:aslcommon>
		$<TARGET_OBJECTS:asl_ipc_user>
	SIBLINGS
		system_c
		system_kernel
		system_info
		libdispatch_shared
		system_malloc
		launch
		platform
		system_blocks
		compiler_rt
		system_notify
		system_pthread
		system_duct
		system_dyld
		xpc
		system_trace
		system_darwin
)

add_dependencies(system_asl_obj syslog_generate_mig_headers)
if (DARLING_PPC)
	foreach (ppc_target system_asl_ppc system_asl_ppc_firstpass)
		add_dependencies(${ppc_target} syslog_generate_mig_ppc_sources)
	endforeach ()
endif ()

install(TARGETS system_asl DESTINATION libexec/darling/usr/lib/system)
