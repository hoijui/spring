# This file is part of the Spring engine (GPL v2 or later), see LICENSE.html

#
# Spring CMake utilities
# ----------------------
#
# Variables set in this file:
# * PATH_SEP_H
# * PATH_SEP_T
# * PATH_DELIM_H
# * PATH_DELIM_T
# * ABS_DIR_REGEX_H
# * ABS_DIR_REGEX_T
# * PIC_FLAG
# * CAT_BIN
# * SORT_SCRIPT
# * STRIP_SCRIPT
# * VAR_REPLACER_SCRIPT
# * DEFINE_HEADER_SCRIPT
#
# Functions and macros defined in this file:
# * FixLibName
# * SetGlobal
# * MakeGlobal 
# * GetParentDir
# * GetListOfSubModules
# * GetVersionFromFile
# * GetLastPathPart
# * CheckMinCMakeVersion
# * CreateStrippedCopiesCommand
# * CreateStrippedCopiesCommands
# * CreateStrippedCopies
# * CreateFilesChecksumFileCommand
# * CreateFilesChecksumVar
# * CreateReplaceVarCommand
# * CreateChecksumDefineHeaderCommand
# * CreateChecksumDefineHeader
#


if   (CMAKE_HOST_WIN32)
	set(PATH_SEP_H      "\\")
	set(PATH_DELIM_H    ";")
	set(ABS_DIR_REGEX_H "^[a-zA-Z]:\\")
	set(CAT_BIN "type")
else (CMAKE_HOST_WIN32)
	set(PATH_SEP_H      "/")
	set(PATH_DELIM_H    ":")
	set(ABS_DIR_REGEX_H "^/")
	set(CAT_BIN "cat")
endif (CMAKE_HOST_WIN32)
if    (WIN32)
	set(PATH_SEP_T      "\\")
	set(PATH_DELIM_T    ";")
	set(ABS_DIR_REGEX_T "^[a-zA-Z]:\\")
else  (WIN32)
	set(PATH_SEP_T      "/")
	set(PATH_DELIM_T    ":")
	set(ABS_DIR_REGEX_T "^/")
endif (WIN32)


# define the fPic compiler flag
if     (APPLE)
	set (PIC_FLAG "-fPIC")
elseif (MINGW)
	set (PIC_FLAG "")
else   ()
	set (PIC_FLAG "-fpic")
endif  ()

set(myAwkScriptsDir "${CMAKE_SOURCE_DIR}/tools/scripts")
set(SORT_SCRIPT          "${myAwkScriptsDir}/checkSumSorter.awk")
set(STRIP_SCRIPT         "${myAwkScriptsDir}/cSourceCompressor.awk")
set(VAR_REPLACER_SCRIPT  "${myAwkScriptsDir}/varReplacer.awk")
set(DEFINE_HEADER_SCRIPT "${myAwkScriptsDir}/cDefineHeaderComposer.awk")


# This is needed because CMake, or at least some versions of it (eg. 2.8),
# falsely use the ".so" suffix under Mac OS X for MODULE's
macro    (FixLibName targetName)
	IF    (UNIX)
		SET_TARGET_PROPERTIES(${targetName} PROPERTIES PREFIX "lib")
		IF    (APPLE)
			SET_TARGET_PROPERTIES(${targetName} PROPERTIES SUFFIX ".dylib")
		ENDIF (APPLE)
	ENDIF (UNIX)
endmacro (FixLibName targetName)


# Create an install target which installs multiple sub-projects.
# Sub-projects have to be specified by paths relative to CMAKE_SOURCE_DIR.
# All install instructions in the specified dirs (recursively) are executed.
# example:
# 	set(myInstallDirs
# 			"rts/builds/default"
# 			"tools/unitsync"
# 			"cont"
# 			"AI"
# 		)
# 	set(myInstallDeps
# 			spring
# 			gamedata
# 			unitsync
# 			C-AIInterface
# 			NullAI
# 			KAIK
# 			ArchiveMover
# 		)
# 	CreateInstallTarget(myPkg myInstallDeps myInstallDirs)
# This creates a new target "install-myPkg"
macro    (CreateInstallTarget targetName var_list_depends var_list_instDirs)
	# Assemble the list of commands
	set(installCmds "")
	foreach    (instDir ${${var_list_instDirs}})
		if    (NOT EXISTS "${CMAKE_SOURCE_DIR}/${instDir}/CMakeLists.txt")
			message(FATAL_ERROR "Not a valid dir for installer target: ${instDir}, \"${CMAKE_SOURCE_DIR}/${instDir}/CMakeLists.txt\" does not exist.")
		endif (NOT EXISTS "${CMAKE_SOURCE_DIR}/${instDir}/CMakeLists.txt")
		set(installCmds ${installCmds} 
			COMMAND "${CMAKE_COMMAND}"
				"-P" "${CMAKE_BINARY_DIR}/${instDir}/cmake_install.cmake"
				# NOTE: The following does not work in CMake 2.6.4
				#"-DCMAKE_INSTALL_COMPONENT=${targetName}"
			)
	endforeach (instDir)

	# Make sure we do have commands at all
	if    ("${installCmds}" STREQUAL "")
		message(FATAL_ERROR "No valid install dirs supplied.")
	endif ("${installCmds}" STREQUAL "")

	# Create a custom install target
	add_custom_target(install-${targetName}
		${installCmds}
		WORKING_DIRECTORY
			"${CMAKE_BINARY_DIR}"
		COMMENT
			"  ${targetName}: Installing ..." VERBATIM
		)
	# This also works for custom targets
	add_dependencies(install-${targetName} ${${var_list_depends}})
endmacro (CreateInstallTarget targetName)


# Sets a variable in global scope
function    (SetGlobal var value)
	set(${var} "${value}" CACHE INTERNAL "" FORCE)
endfunction (SetGlobal)


# Makes variables available in global scope
# MakeGlobal(var0 [var1 [var2 [var3 ...]]])
function    (MakeGlobal)
	foreach    (var ${ARGV})
		SetGlobal(${var} "${${var}}")
	endforeach (var)
endfunction (MakeGlobal)


# Evaluates the parent dir of a path
macro    (GetParentDir var_ret_parent path)
	string(REGEX REPLACE "[\\/][^\\/]*$" "" ${var_ret_parent} "${path}")
endmacro (GetParentDir)


# Find all CMakeLists.txt files in sub-directories
macro    (GetListOfSubModules list_var)
	file(GLOB ${list_var} RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" FOLLOW_SYMLINKS "${CMAKE_CURRENT_SOURCE_DIR}/*/CMakeLists.txt")

	# Strip away the "/CMakeLists.txt" parts, so we end up with just a list of dirs,
	# for example: AAI;RAI;KAIK
	string(REPLACE "//CMakeLists.txt" "" ${list_var} "${${list_var}}")
endmacro (GetListOfSubModules list_var)


# Gets the version from a text file.
# (actually just reads the text file content into a variable)
macro    (GetVersionFromFile vers_var vers_file)
	if    (EXISTS ${vers_file})
		file(STRINGS "${vers_file}" ${vers_var} LIMIT_COUNT 1)
	else  (EXISTS ${vers_file})
		set(${vers_var} "UNKNOWN_VERSION")
	endif (EXISTS ${vers_file})
endmacro (GetVersionFromFile vers_var vers_file)


# Returns the name of the dir or file specified by a path.
# example: "/A/B/C" -> "C"
macro    (GetLastPathPart part_var dir)
	string(REGEX REPLACE ".*[\\/]" "" ${part_var} ${dir})
endmacro (GetLastPathPart part_var dir)


# Create an absolute directory from a base- and a relative-dir
function    (MakeAbsolute absDir_var baseDir relDir)
	set(_absDir "${baseDir}")
	if    (NOT "${relDir}" STREQUAL "")
		set(_absDir "${_absDir}/${relDir}")
	endif (NOT "${relDir}" STREQUAL "")
	set(${absDir_var} ${_absDir} PARENT_SCOPE)
endfunction (MakeAbsolute)


# Gets the version from a text file (${CMAKE_CURRENT_SOURCE_DIR}/VERSION),
# and prepare a file for dependency tracking.
# The project will reconfigure whenever the VERSION file gets touched.
macro    (GetVersionPlusDepFile vers_var versDepFile_var)
	set(myVersionFile    "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
	set(myVersionDepFile "${CMAKE_CURRENT_BINARY_DIR}/VERSION")
	if    (EXISTS ${myVersionFile})
		GetVersionFromFile(${vers_var} "${myVersionFile}")
		configure_file("${myVersionFile}" "${myVersionDepFile}" COPYONLY)
		set_source_files_properties("${myVersionDepFile}" PROPERTIES HEADER_FILE_ONLY TRUE)
		set_source_files_properties("${myVersionDepFile}" PROPERTIES GENERATED TRUE)
		set(${versDepFile_var} "${myVersionDepFile}")
	else  (EXISTS ${myVersionFile})
		set(${vers_var}        "UNKNOWN_VERSION")
		set(${versDepFile_var} "${myVersionFile}")
	endif (EXISTS ${myVersionFile})
endmacro (GetVersionPlusDepFile vers_var versDepFile_var)


# Recursively lists all native source files in a given directory,
# relative to _relDir, or absolut, if _relDir == "".
macro    (GetNativeSourcesRecursive _var _dir _relDir)
	set(NATIVE_SOURCE_EXTENSIONS ".c;.cpp;.c++;.cxx")
	foreach    (_ext ${NATIVE_SOURCE_EXTENSIONS})
		# Recursively get sources for source extension _ext
		if    ("${_relDir}" STREQUAL "")
			file(GLOB_RECURSE _sources FOLLOW_SYMLINKS "${_dir}/*${_ext}")
		else  ("${_relDir}" STREQUAL "")
			file(GLOB_RECURSE _sources RELATIVE "${_relDir}" FOLLOW_SYMLINKS "${_dir}/*${_ext}")
		endif ("${_relDir}" STREQUAL "")
		# Concatenate to previous results
		if    ("${_sources}" STREQUAL "" OR "${${_var}}" STREQUAL "")
			set(${_var} "${${_var}}${_sources}")
		else  ("${_sources}" STREQUAL "" OR "${${_var}}" STREQUAL "")
			set(${_var} "${${_var}};${_sources}")
		endif ("${_sources}" STREQUAL "" OR "${${_var}}" STREQUAL "")
	endforeach (_ext)
endmacro (GetNativeSourcesRecursive _var _dir _relDir)



macro    (CheckMinCMakeVersion res_var major minor patch)
	SET(${res_var} FALSE)
	IF     (${CMAKE_MAJOR_VERSION} GREATER ${major})
		SET(${res_var} TRUE)
	ELSEIF (${CMAKE_MAJOR_VERSION} EQUAL ${major})
		IF     (${CMAKE_MINOR_VERSION} GREATER ${minor})
			SET(${res_var} TRUE)
		ELSEIF (${CMAKE_MINOR_VERSION} EQUAL ${minor})
			IF     (${CMAKE_PATCH_VERSION} GREATER ${patch})
				SET(${res_var} TRUE)
			ELSEIF (${CMAKE_PATCH_VERSION} EQUAL ${patch})
				SET(${res_var} TRUE)
			ENDIF  ()
		ENDIF  ()
	ENDIF  ()
endmacro (CheckMinCMakeVersion res_var major minor patch)



# XXX DEPRECATED, do not use this one, but the CreateStrippedCopiesCommands macro below! XXX
# Creates a command that copies source files, stripping the logic irrelevant
# stuff (comments, white-spaces) as much as possible in the process.
macro(CreateStrippedCopiesCommand var_sourceFiles outputDir var_ret_outputFiles commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for stripping source files!")
	endif (NOT AWK_FOUND)
	foreach    (fileName ${${var_sourceFiles}})
		set(currentSrcFile  "${fileName}")
		string(REGEX REPLACE "^.*[\\/]" "" currentStrpFileName "${fileName}")
		set(currentStrpFile "${outputDir}/${currentStrpFileName}")
		list(APPEND ${var_ret_outputFiles} "${currentStrpFile}")
		set(strpCommands
			${strpCommands}
			COMMAND "${AWK_BIN}" "-f" "${STRIP_SCRIPT}" "${currentSrcFile}" ">" "${currentStrpFile}"
			)
	endforeach (fileName)
	set_source_files_properties(${${var_ret_outputFiles}} PROPERTIES GENERATED TRUE)

	add_custom_command(
		OUTPUT
			${${var_ret_outputFiles}}
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory"
			"${outputDir}"
		${strpCommands}
		DEPENDS
			"${STRIP_SCRIPT}"
			${${var_sourceFiles}}
		COMMENT
			"${commandComment}" VERBATIM
		)
endmacro(CreateStrippedCopiesCommand var_sourceFiles outputDir var_ret_outputFiles commandComment)


# Creates commands that copy source files, stripping the logic irrelevant
# stuff (comments, white-spaces) as much as possible in the process.
macro(CreateStrippedCopiesCommands var_sourceFiles outputDir var_ret_outputFiles commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for stripping source files!")
	endif (NOT AWK_FOUND)
	set(${var_ret_outputFiles} )
	foreach    (fileName ${${var_sourceFiles}})
		set(currentSrcFile  "${fileName}")
		string(REGEX REPLACE "^.*[\\/]" "" currentStrpFileName "${fileName}")
		set(currentStrpFile "${outputDir}/${currentStrpFileName}")
		list(APPEND ${var_ret_outputFiles} "${currentStrpFile}")

		add_custom_command(
			OUTPUT
				"${currentStrpFile}"
			COMMAND "${CMAKE_COMMAND}"
				"-E" "make_directory"
				"${outputDir}"
			COMMAND "${AWK_BIN}"
				"-f" "${STRIP_SCRIPT}"
				"${currentSrcFile}" ">" "${currentStrpFile}"
			DEPENDS
				"${STRIP_SCRIPT}"
				"${currentSrcFile}"
			#COMMENT
			#	"${commandComment} - ${currentStrpFileName}" VERBATIM
			)
	endforeach (fileName)
	set_source_files_properties(${${var_ret_outputFiles}} PROPERTIES GENERATED TRUE)
endmacro(CreateStrippedCopiesCommands var_sourceFiles outputDir var_ret_outputFiles commandComment)

# Copy source files and strip the logic irrelevant stuff
# (comments, white-spaces) as much as possible in the process.
macro(CreateStrippedCopies var_sourceFiles outputDir var_ret_outputFiles commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for stripping source files!")
	endif (NOT AWK_FOUND)
	set(${var_ret_outputFiles} )
	foreach    (fileName ${${var_sourceFiles}})
		set(currentSrcFile  "${fileName}")
		string(REGEX REPLACE "^.*[\\/]" "" currentStrpFileName "${fileName}")
		set(currentStrpFile "${outputDir}/${currentStrpFileName}")
		list(APPEND ${var_ret_outputFiles} "${currentStrpFile}")

		execute_process(
			COMMAND "${CMAKE_COMMAND}"
				"-E" "make_directory"
				"${outputDir}"
			COMMAND "${AWK_BIN}"
				"-f" "${STRIP_SCRIPT}"
				"${currentSrcFile}"
			OUTPUT_FILE
				"${currentStrpFile}"
			OUTPUT_QUIET
			)
	endforeach (fileName)
	set_source_files_properties(${${var_ret_outputFiles}} PROPERTIES GENERATED TRUE)
endmacro(CreateStrippedCopies var_sourceFiles outputDir var_ret_outputFiles commandComment)


# Creates a command, with the outputFile as output, and the sourceFiles as
# depends, which if executed, creates a checkSum string in the
# outputFile (no new-line before EOF).
macro(CreateFilesChecksumFileCommand var_sourceFiles outputFile commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for creating checksum files!")
	endif (NOT AWK_FOUND)
	set_source_files_properties("${outputFile}" PROPERTIES GENERATED TRUE)
	set(sumsFile       "${outputFile}_sums")
	set(sumsFileSorted "${sumsFile}_sorted")
	set(sumsFileSingle "${sumsFile}_single")
	set_source_files_properties(
		"${outputFile}"
		"${sumsFile}"
		"${sumsFileSorted}"
		"${sumsFileSingle}"
		PROPERTIES
			GENERATED TRUE
		)
	GetParentDir(outputFileDir "${outputFile}")

	add_custom_command(
		OUTPUT
			"${outputFile}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory"
			"${outputFileDir}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "md5sum"
			${${var_sourceFiles}} ">" "${sumsFile}"
		COMMAND "${AWK_BIN}"
			"-f" "${SORT_SCRIPT}"
			"${sumsFile}" ">" "${sumsFileSorted}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "md5sum"
			"${sumsFileSorted}" ">" "${sumsFileSingle}"
		COMMAND "${AWK_BIN}"
			"-f" "${SORT_SCRIPT}"
			"${sumsFileSingle}" ">" "${outputFile}"
		# We can not delete these temporary files, as it would trigger the above
		# commands for each build, even if not required.
		#COMMAND "${CMAKE_COMMAND}"
		#	"-E" "remove" "-f"
		#	"${sumsFile}"
		#	"${sumsFileSorted}"
		#	"${sumsFileSingle}"
		DEPENDS
			"${SORT_SCRIPT}"
			${${var_sourceFiles}}
		COMMENT
			"${commandComment}" VERBATIM
		)
endmacro(CreateFilesChecksumFileCommand var_sourceFiles outputFile commandComment)

# Creates a checkSum string in the outputFile (no new-line before EOF),
# describing the contents of the sourceFiles.
macro(CreateFilesChecksumVar var_sourceFiles var_output commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for creating checksum files!")
	endif (NOT AWK_FOUND)
	set(outputFileDir  "${CMAKE_BINARY_DIR}/src-generated")
	set(sumsFile       "${outputFileDir}/${var_output}_sums")
	set(sumsFileSorted "${sumsFile}_sorted")
	set(sumsFileSingle "${sumsFile}_single")

	execute_process(
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory"
			"${outputFileDir}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "md5sum"
			${${var_sourceFiles}}
		OUTPUT_FILE
			"${sumsFile}"
		OUTPUT_QUIET
		)
	execute_process(
		COMMAND "${AWK_BIN}"
			"-f" "${SORT_SCRIPT}"
			"${sumsFile}"
		OUTPUT_FILE
			"${sumsFileSorted}"
		OUTPUT_QUIET
		)
	execute_process(
		COMMAND "${CMAKE_COMMAND}"
			"-E" "md5sum"
			"${sumsFileSorted}"
		OUTPUT_FILE
			"${sumsFileSingle}"
		OUTPUT_QUIET
		)
	execute_process(
		COMMAND "${AWK_BIN}"
			"-f" "${SORT_SCRIPT}"
			"${sumsFileSingle}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "remove" "-f"
			"${sumsFile}"
			"${sumsFileSorted}"
			"${sumsFileSingle}"
		OUTPUT_VARIABLE
			"${var_output}"
		OUTPUT_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE
		)
endmacro(CreateFilesChecksumVar var_sourceFiles var_output commandComment)


# Creates a command, with the outputFile as output, and the inputFile as
# depends, which if executed, replaces @@varName@@ with the content of
# varValueFile.
macro(CreateReplaceVarCommand inputFile outputFile varName varValueFile commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for replacing var values in files!")
	endif (NOT AWK_FOUND)
	#set(commandComment "Replacing \@\@${varName}\@\@ with contents of ${varValueFile}")
	set_source_files_properties("${outputFile}" PROPERTIES GENERATED TRUE)
	GetParentDir(outputFileDir "${outputFile}")

	add_custom_command(
		OUTPUT
			"${outputFile}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory" "${outputFileDir}"
		COMMAND "${AWK_BIN}"
			"-f" "${VAR_REPLACER_SCRIPT}"
			"-v" "VAR_SEPARATOR=@@"
			"-v" "VAR_NAME=${varName}"
			"-v" "VAR_VALUE_FILE=${varValueFile}"
			"${inputFile}" ">" "${outputFile}"
		DEPENDS
			"${VAR_REPLACER_SCRIPT}"
			"${inputFile}"
			"${varValueFile}"
		COMMENT
			"${commandComment}" VERBATIM
		)
endmacro(CreateReplaceVarCommand inputFile outputFile varName varValueFile commandComment)


# Creates a command, with the headerFile as output, and the sourceFile as
# depends, which if executed, creates the C headerFile, with a string define
# which has the contents of the sourceFile as value.
macro(CreateChecksumDefineHeaderCommand sourceFile headerFile defineName commandComment)
	if    (NOT AWK_FOUND)
		message(FATAL_ERROR "AWK binary was not found. It is required for writing native define header files!")
	endif (NOT AWK_FOUND)
	set_source_files_properties("${headerFile}" PROPERTIES GENERATED TRUE)
	GetParentDir(headerFileDir "${headerFile}")

	add_custom_command(
		OUTPUT
			"${headerFile}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory"
			"${headerFileDir}"
		COMMAND "${AWK_BIN}"
			"-f" "${DEFINE_HEADER_SCRIPT}"
			"-v" "DEF_NAME=${defineName}"
			"-v" "DEF_VALUE_FILE=${sourceFile}"
			"-v" "DEF_AS_STRING=1"
			">" "${headerFile}"
		#COMMAND "${CMAKE_COMMAND}"
		#	"-E" "echo_append"
		#	"#define ${defineName} \"" ">" "${headerFile}"
		#COMMAND "${CAT_BIN}"
		#	"${sourceFile}" ">>" "${headerFile}"
		#COMMAND "${CMAKE_COMMAND}"
		#	"-E" "echo"
		#	"\"" ">>" "${headerFile}"
		#COMMAND "${CMAKE_COMMAND}"
		#	"-E" "echo"
		#	"" ">>" "${headerFile}" # new-line
		DEPENDS
			"${DEFINE_HEADER_SCRIPT}"
			"${sourceFile}"
		COMMENT
			"${commandComment}" VERBATIM
		)
endmacro(CreateChecksumDefineHeaderCommand sourceFile headerFile defineName commandComment)

# Creates the C headerFile, with a string define
# which has the contents of the sourceFile as value.
macro(CreateChecksumDefineHeader var_source headerFile defineName commandComment)
	set_source_files_properties("${headerFile}" PROPERTIES GENERATED TRUE)
	GetParentDir(headerFileDir "${headerFile}")

	execute_process(
		COMMAND "${CMAKE_COMMAND}"
			"-E" "make_directory"
			"${headerFileDir}"
		COMMAND "${CMAKE_COMMAND}"
			"-E" "echo"
			"#define ${defineName} \"${${var_source}}\""
		OUTPUT_FILE
			"${headerFile}"
		OUTPUT_QUIET
		)
endmacro(CreateChecksumDefineHeader var_source headerFile defineName commandComment)

