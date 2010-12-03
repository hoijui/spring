# This file is part of the Spring engine (GPL v2 or later), see LICENSE.html

#
# Spring source files checksum generators
# ---------------------------------------
#
# Variables set in this file:
# * GENERATED_SOURCE_DIR
# * CHECKSUM_AI_ALL
# * CHECKSUM_AI_INTERFACE
# * CHECKSUM_AI_SKIRMISH
# * CHECKSUM_HEADER_AI_ALL
# * CHECKSUM_HEADER_AI_INTERFACE
# * CHECKSUM_HEADER_AI_SKIRMISH
# * CHECKSUM_HEADERS
#
# Functions and macros defined in this file:
#
# Targets defined in this file:
# * checksum-ai-all
# * checksum-ai-interface
# * checksum-ai-skirmish
# * checksum-ai-header-all
# * checksum-ai-header-interface
# * checksum-ai-header-skirmish
# * checksums-ai
# * checksums-ai-header
#


FIND_PACKAGE(AWK)

set(strpSrc              "${CMAKE_BINARY_DIR}/src-stripped")
set(aiHeadersHome        "rts/ExternalAI/Interface")
set(strpSrcAiHeadersHome "${strpSrc}/${aiHeadersHome}")
set(aiCheckSumsTarget    "aiCheckSums")
set(aiHeadersDir         "${CMAKE_SOURCE_DIR}/${aiHeadersHome}")
set(aiHeadersAll
	"${aiHeadersDir}/AISCommands.h"
	"${aiHeadersDir}/AISEvents.h"
	"${aiHeadersDir}/ELevelOfSupport.h"
	"${aiHeadersDir}/SAIInterfaceCallback.h"
	"${aiHeadersDir}/SAIInterfaceLibrary.h"
	"${aiHeadersDir}/SSkirmishAICallback.h"
	"${aiHeadersDir}/SSkirmishAILibrary.h"
	"${aiHeadersDir}/aidefines.h"
	)
set(aiHeadersStrpInterface
	"${strpSrcAiHeadersHome}/ELevelOfSupport.h"
	"${strpSrcAiHeadersHome}/SAIInterfaceCallback.h"
	"${strpSrcAiHeadersHome}/SAIInterfaceLibrary.h"
	"${strpSrcAiHeadersHome}/SSkirmishAILibrary.h"
	"${strpSrcAiHeadersHome}/aidefines.h"
	)
set(aiHeadersStrpSkirmish
	"${strpSrcAiHeadersHome}/AISCommands.h"
	"${strpSrcAiHeadersHome}/AISEvents.h"
	"${strpSrcAiHeadersHome}/ELevelOfSupport.h"
	"${strpSrcAiHeadersHome}/SSkirmishAICallback.h"
	"${strpSrcAiHeadersHome}/SSkirmishAILibrary.h"
	"${strpSrcAiHeadersHome}/aidefines.h"
	)

SetGlobal(GENERATED_SOURCE_DIR         "${CMAKE_BINARY_DIR}/src-generated")
include_directories("${GENERATED_SOURCE_DIR}")
SetGlobal(CHECKSUM_AI_ALL              "${GENERATED_SOURCE_DIR}/AIChecksumAll.txt")
SetGlobal(CHECKSUM_AI_INTERFACE        "${GENERATED_SOURCE_DIR}/AIChecksumInterface.txt")
SetGlobal(CHECKSUM_AI_SKIRMISH         "${GENERATED_SOURCE_DIR}/AIChecksumSkirmish.txt")
SetGlobal(CHECKSUM_HEADER_AI_ALL       "${GENERATED_SOURCE_DIR}/AIHeadersChecksumAll.h")
SetGlobal(CHECKSUM_HEADER_AI_INTERFACE "${GENERATED_SOURCE_DIR}/AIHeadersChecksumInterface.h")
SetGlobal(CHECKSUM_HEADER_AI_SKIRMISH  "${GENERATED_SOURCE_DIR}/AIHeadersChecksumSkirmish.h")
set(CHECKSUM_HEADERS )
list(APPEND CHECKSUM_HEADERS
	"${CHECKSUM_HEADER_AI_ALL}"
	"${CHECKSUM_HEADER_AI_INTERFACE}"
	"${CHECKSUM_HEADER_AI_SKIRMISH}")
MakeGlobal(CHECKSUM_HEADERS)

set(EXEC_AT_BUILD_TIME TRUE)
if    (EXEC_AT_BUILD_TIME)
	CreateStrippedCopiesCommands(aiHeadersAll "${strpSrcAiHeadersHome}" strpSrcAiHeaders
		"  ${aiCheckSumsTarget}: Stripping AI API C headers")

	CreateFilesChecksumFileCommand(strpSrcAiHeaders "${CHECKSUM_AI_ALL}"
		"  ${aiCheckSumsTarget}: MD5-hashing stripped AI API C headers")
	CreateFilesChecksumFileCommand(aiHeadersStrpInterface "${CHECKSUM_AI_INTERFACE}"
		"  ${aiCheckSumsTarget}: MD5-hashing stripped AI Interface API C headers")
	CreateFilesChecksumFileCommand(aiHeadersStrpSkirmish "${CHECKSUM_AI_SKIRMISH}"
		"  ${aiCheckSumsTarget}: MD5-hashing stripped Skirmish AI API C headers")

	CreateChecksumDefineHeaderCommand("${CHECKSUM_AI_ALL}" "${CHECKSUM_HEADER_AI_ALL}"
		"CHECKSUM_AI_ALL"
		"  ${aiCheckSumsTarget}: Creating AI API CheckSum header")
	CreateChecksumDefineHeaderCommand("${CHECKSUM_AI_INTERFACE}" "${CHECKSUM_HEADER_AI_INTERFACE}"
		"CHECKSUM_AI_INTERFACE"
		"  ${aiCheckSumsTarget}: Creating AI Interface API CheckSum header")
	CreateChecksumDefineHeaderCommand("${CHECKSUM_AI_SKIRMISH}" "${CHECKSUM_HEADER_AI_SKIRMISH}"
		"CHECKSUM_AI_SKIRMISH"
		"  ${aiCheckSumsTarget}: Creating Skirmish AI API CheckSum header")

	# We can not rely on the sources as deps only, in targets defined in
	# sub-CMakeLists.txt-scripts, but have to use these targets too.
	# (due to a cmake or make limitation)
	add_custom_target(checksum-ai-all              SOURCES "${CHECKSUM_AI_ALL}")
	add_custom_target(checksum-ai-interface        SOURCES "${CHECKSUM_AI_INTERFACE}")
	add_custom_target(checksum-ai-skirmish         SOURCES "${CHECKSUM_AI_SKIRMISH}")
	add_custom_target(checksum-ai-header-all       SOURCES "${CHECKSUM_HEADER_AI_ALL}")
	add_custom_target(checksum-ai-header-interface SOURCES "${CHECKSUM_HEADER_AI_INTERFACE}")
	add_custom_target(checksum-ai-header-skirmish  SOURCES "${CHECKSUM_HEADER_AI_SKIRMISH}")

	add_dependencies(checksum-ai-header-all       checksum-ai-all)
	add_dependencies(checksum-ai-header-interface checksum-ai-interface)
	add_dependencies(checksum-ai-header-skirmish  checksum-ai-skirmish)

	add_custom_target(checksums-ai)
	add_dependencies( checksums-ai
			checksum-ai-all
			checksum-ai-interface
			checksum-ai-skirmish
		)
	add_custom_target(checksums-ai-header)
	add_dependencies( checksums-ai-header
			checksum-ai-header-all
			checksum-ai-header-interface
			checksum-ai-header-skirmish
		)
else  (EXEC_AT_BUILD_TIME)
	CreateStrippedCopies(aiHeadersAll "${strpSrcAiHeadersHome}" strpSrcAiHeaders
		"  ${aiCheckSumsTarget}: Stripping AI API C headers")

	CreateFilesChecksumVar(strpSrcAiHeaders CHECKSUM_AI_ALL
		"  ${aiCheckSumsTarget}: MD5-hashing stripped AI API C headers")
	CreateFilesChecksumVar(aiHeadersStrpInterface CHECKSUM_AI_INTERFACE
		"  ${aiCheckSumsTarget}: MD5-hashing stripped AI Interface API C headers")
	CreateFilesChecksumVar(aiHeadersStrpSkirmish CHECKSUM_AI_SKIRMISH
		"  ${aiCheckSumsTarget}: MD5-hashing stripped Skirmish AI API C headers")

	CreateChecksumDefineHeader(CHECKSUM_AI_ALL "${CHECKSUM_HEADER_AI_ALL}"
		"CHECKSUM_AI_ALL"
		"  ${aiCheckSumsTarget}: Creating AI API CheckSum header")
	CreateChecksumDefineHeader(CHECKSUM_AI_INTERFACE "${CHECKSUM_HEADER_AI_INTERFACE}"
		"CHECKSUM_AI_INTERFACE"
		"  ${aiCheckSumsTarget}: Creating AI Interface API CheckSum header")
	CreateChecksumDefineHeader(CHECKSUM_AI_SKIRMISH "${CHECKSUM_HEADER_AI_SKIRMISH}"
		"CHECKSUM_AI_SKIRMISH"
		"  ${aiCheckSumsTarget}: Creating Skirmish AI API CheckSum header")

	# for testing only
	add_custom_target(${aiCheckSumsTarget}
		SOURCES
			"${CHECKSUM_HEADER_AI_ALL}"
			"${CHECKSUM_HEADER_AI_INTERFACE}"
			"${CHECKSUM_HEADER_AI_SKIRMISH}"
		)
endif (EXEC_AT_BUILD_TIME)
