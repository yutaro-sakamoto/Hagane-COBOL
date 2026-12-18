TARGET_JAR = app/build/libs/libcobj.jar
COBJ_IDX = bin/cobj-idx
COBJ_API = bin/cobj-api
COBJ_TRACEDIFF = bin/cobj-tracediff

SRC_FILES = \
	settings.gradle.kts \
	./app/build.gradle.kts \
	./app/src/main/java/org/haganecobol/libcobj/Const.java \
	./app/src/main/java/org/haganecobol/libcobj/call/CobolResolve.java \
	./app/src/main/java/org/haganecobol/libcobj/call/CobolRunnable.java \
	./app/src/main/java/org/haganecobol/libcobj/call/CobolSystemRoutine.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolCallParams.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolConstant.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolExternal.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolInspect.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolModule.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolRunUnit.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolUtil.java \
	./app/src/main/java/org/haganecobol/libcobj/common/GetInt.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolCheck.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolControl.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolIntrinsic.java \
	./app/src/main/java/org/haganecobol/libcobj/common/CobolString.java \
	./app/src/main/java/org/haganecobol/libcobj/common/GetAbstractCobolField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/AbstractCobolField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolAlphanumericField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolFieldAttribute.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNationalAllField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNumericBinaryField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNumericField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolAlphanumericAllField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolDataStorage.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolFieldFactory.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNationalEditedField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNumericDoubleField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNumericPackedField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolAlphanumericEditedField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolDecimal.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolGroupField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNationalField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolNumericEditedField.java \
	./app/src/main/java/org/haganecobol/libcobj/data/CobolPointerRegistry.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolExceptionId.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolStopRunException.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolStopRunSignal.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolExceptionInfo.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolExceptionTabCode.java \
	./app/src/main/java/org/haganecobol/libcobj/exceptions/CobolRuntimeException.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolFileSort.java \
	./app/src/main/java/org/haganecobol/libcobj/file/JvmFileLockRegistry.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolLineSequentialFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolSort.java \
	./app/src/main/java/org/haganecobol/libcobj/file/IndexedCursor.java \
	./app/src/main/java/org/haganecobol/libcobj/file/Linage.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolFileFactory.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolIndexedFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolRelativeFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/FileIO.java \
	./app/src/main/java/org/haganecobol/libcobj/file/IndexedFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/MemoryStruct.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolFileKey.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolItem.java \
	./app/src/main/java/org/haganecobol/libcobj/file/CobolSequentialFile.java \
	./app/src/main/java/org/haganecobol/libcobj/file/FileStruct.java \
	./app/src/main/java/org/haganecobol/libcobj/file/KeyComponent.java \
	./app/src/main/java/org/haganecobol/libcobj/termio/CobolTerminal.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolResultSetException.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolResultSet.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolCallResult.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolResultInt.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolResultString.java \
	./app/src/main/java/org/haganecobol/libcobj/ui/CobolResultDouble.java \ 
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/IndexedFileUtilMain.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/CobolFileKeyInfo.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/ErrorLib.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/LoadResult.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/UserDataFormat.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/RecordReader.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/RecordWriter.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/StdinRecordReader.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/FileSeqRecordReader.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/indexed_file/FileLineSeqRecordReader.java\
	./app/src/main/java/org/haganecobol/libcobj/user_util/cobj_api/ApiFiles.java \
	./app/src/main/java/org/haganecobol/libcobj/user_util/cobj_api/ApiFilesOptions.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/CobolEsql.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/CobolEsqlBackendInterface.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/AbstractCobolEsqlBackend.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/CobolEsqlBackendPostgresql.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/CobolEsqlBackendFactory.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/CobolDataConverter.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/SqlCA.java \
	./app/src/main/java/org/haganecobol/libcobj/sql/BulkFetchConfig.java \
	./app/src/main/java/org/haganecobol/libcobj/trace/BehaviorTrace.java \
	./app/src/main/java/org/haganecobol/libcobj/trace/BehaviorTraceDiff.java

TEST_FILE = \
	./app/src/test/java/org/haganecobol/libcobj/user_util/cobj_api/ApiFilesTest.java

all: $(TARGET_JAR)

$(TARGET_JAR): $(SRC_FILES)
	./gradlew shadowJar

clean:
	rm -rf $(TARGET_JAR)

install: $(TARGET_JAR) $(COBJ_IDX) $(COBJ_API) $(COBJ_TRACEDIFF)
	mkdir -p $(DESTDIR)$(prefix)/lib/hagane-cobol/
	install $(TARGET_JAR) $(DESTDIR)$(prefix)/lib/hagane-cobol/
	install $(COBJ_IDX) $(DESTDIR)$(prefix)/bin/
	install $(COBJ_API) $(DESTDIR)$(prefix)/bin/
	install $(COBJ_TRACEDIFF) $(DESTDIR)$(prefix)/bin/

test:
	./gradlew test
	rm -f ./app/testController.java ./app/testRecord.java
