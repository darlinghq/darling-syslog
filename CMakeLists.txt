project(syslog)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/libsystem_asl.tproj/include)

mig(aslcommon/asl_ipc.defs)

if (DARLING_PPC)
	# the ppc slice compiles the client stubs generated for it by the GCC based mig run
	set(MIG_MULTIARCH ppc)
	mig(aslcommon/asl_ipc.defs)
	unset(MIG_MULTIARCH)
	set(asl_ipc_ppc_user_source "${CMAKE_CURRENT_BINARY_DIR}/aslcommon/asl_ipc-ppc-User.c")
	add_custom_target(syslog_generate_mig_ppc_sources DEPENDS "${asl_ipc_ppc_user_source}")
endif ()

create_symlink(
	"${DARLING_ROOT_RELATIVE_TO_SDK}/../../src/external/syslog/aslcommon/asl_ipc.h"
	"${CMAKE_BINARY_DIR}/${DARLING_SDK_RELATIVE_PATH}/usr/include/asl_ipc.h"
)

add_custom_target(syslog_generate_mig_headers
	DEPENDS
		"${CMAKE_CURRENT_BINARY_DIR}/aslcommon/asl_ipc.h"
)

add_darling_object_library(asl_ipc_user
	aslcommon/asl_ipcUser.c
)
make_fat(asl_ipc_user)

add_darling_object_library(asl_ipc_server
	aslcommon/asl_ipcServer.c
)
make_fat(asl_ipc_server)

# Each of these compiles output of mig: without the dependency a parallel make runs it once for every one, at the same time
foreach (target asl_ipc_user asl_ipc_server asl_ipc_xtrace_mig)
	if (TARGET ${target})
		add_dependencies(${target} syslog_generate_mig_headers)
	endif ()
endforeach ()

add_subdirectory(aslcommon)
add_subdirectory(libsystem_asl.tproj)
add_subdirectory(syslogd.tproj)
add_subdirectory(aslmanager.tproj)
add_subdirectory(util.tproj)
