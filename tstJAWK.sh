#!/bin/sh

SRC_ROOT=/home/robin/Projects/spring/repos/develop
BLD_ROOT=/home/robin/Projects/spring/builds/cmake/develop/linux64/debug/AI

cat ${SRC_ROOT}/AI/Wrappers/CUtils/bin/common.awk > ${SRC_ROOT}/CONCATTED_SCRIPT.awk
cat ${SRC_ROOT}/AI/Wrappers/CUtils/bin/commonDoc.awk >> ${SRC_ROOT}/CONCATTED_SCRIPT.awk
cat ${SRC_ROOT}/AI/Interfaces/Java/bin/native_wrappCallback.awk >> ${SRC_ROOT}/CONCATTED_SCRIPT.awk

JAWK_JAR=/home/robin/src/jawk/target/jawk-1.03-SNAPSHOT-stand-alone.jar

#AWK_BIN=awk
AWK_BIN="java -Djawk.verbose=true -jar ${JAWK_JAR}"

# run JAWK
${AWK_BIN} \
	-v SPRING_SOURCE_DIR=/home/robin/Projects/spring/repos/develop \
	-v INTERFACE_SOURCE_DIR=${SRC_ROOT}/AI/Interfaces/Java/src/main/java \
	-v GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main \
	-v NATIVE_GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main/native \
	-v JAVA_GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main/java \
	\
	-f ${SRC_ROOT}/AI/Wrappers/CUtils/bin/common.awk \
	-f ${SRC_ROOT}/AI/Wrappers/CUtils/bin/commonDoc.awk \
	-f ${SRC_ROOT}/AI/Interfaces/Java/bin/native_wrappCallback.awk \
	\
	-Z \
	\
	${SRC_ROOT}/rts/ExternalAI/Interface/SSkirmishAICallback.h

echo ""
echo "XXXXXXXXXX"
echo ""

# execute the generated Java class file
java -cp ".:${JAWK_JAR}" AwkScript \
	-v SPRING_SOURCE_DIR=/home/robin/Projects/spring/repos/develop \
	-v INTERFACE_SOURCE_DIR=${SRC_ROOT}/AI/Interfaces/Java/src/main/java \
	-v GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main \
	-v NATIVE_GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main/native \
	-v JAVA_GENERATED_SOURCE_DIR=${BLD_ROOT}/Interfaces/Java/src-generated/main/java \
	\
	${SRC_ROOT}/rts/ExternalAI/Interface/SSkirmishAICallback.h

echo ""
echo "YYYYYYYYYYY"
echo ""

${AWK_BIN} \
	-f /home/robin/src/jawk/tmp/ex/fib.awk \
	-Z
	
echo ""
echo "uuu"
echo ""

java -Djawk.verbose=true -cp ".:${JAWK_JAR}" AwkScript


echo ""
echo "ZZZZZZZZZZZ"
echo ""


exit

	-f ${SRC_ROOT}/AI/Wrappers/CUtils/bin/common.awk \
	-f ${SRC_ROOT}/AI/Wrappers/CUtils/bin/commonDoc.awk \
	-f ${SRC_ROOT}/AI/Interfaces/Java/bin/native_wrappCallback.awk \

	-f ${SRC_ROOT}/CONCATTED_SCRIPT.awk \
