#include <fltkernel.h>

PFLT_FILTER hLab09mf = NULL;
PDRIVER_OBJECT Lab09mfObj;

NTSTATUS UnloadFilterCallback(FLT_FILTER_UNLOAD_FLAGS Flags) {
	UNREFERENCED_PARAMETER(Flags);
	FltUnregisterFilter(hLab09mf);
	return STATUS_SUCCESS;
}

FLT_PREOP_CALLBACK_STATUS PreOperationCreate(
	_Inout_ PFLT_CALLBACK_DATA data,
	_In_ PCFLT_RELATED_OBJECTS fltObjects,
	_Flt_CompletionContext_Outptr_ PVOID* CompletionContext
) {
	UNREFERENCED_PARAMETER(CompletionContext);
	UNREFERENCED_PARAMETER(fltObjects);
	PFLT_FILE_NAME_INFORMATION fileNameInfo = NULL;
	NTSTATUS code = FltGetFileNameInformation(
		data, 
		FLT_FILE_NAME_NORMALIZED | FLT_FILE_NAME_QUERY_DEFAULT,
		&fileNameInfo);
	if (NT_SUCCESS(code)) {
		LARGE_INTEGER sysTime, localTime;
		KeQuerySystemTimePrecise(&sysTime);
		ExSystemTimeToLocalTime(&sysTime, &localTime);
		TIME_FIELDS time;
		RtlTimeToTimeFields(&localTime, &time);
		DbgPrint("File name: %wZ, IRP_MJ_CREATE, Time: %02d/%02d/%04d %02d:%02d:%02d\n", 
			&fileNameInfo->Name, time.Day, time.Month, time.Year, time.Hour, time.Minute, time.Second);
		FltReleaseFileNameInformation(fileNameInfo);
	}
	return FLT_PREOP_SUCCESS_NO_CALLBACK;
}

FLT_PREOP_CALLBACK_STATUS PreOperationDelete(
	_Inout_ PFLT_CALLBACK_DATA data,
	_In_ PCFLT_RELATED_OBJECTS fltObjects,
	_Flt_CompletionContext_Outptr_ PVOID* CompletionContext
) {
	UNREFERENCED_PARAMETER(CompletionContext);
	UNREFERENCED_PARAMETER(fltObjects);
	PFLT_FILE_NAME_INFORMATION fileNameInfo = NULL;
	NTSTATUS code = FltGetFileNameInformation(
		data,
		FLT_FILE_NAME_NORMALIZED | FLT_FILE_NAME_QUERY_DEFAULT,
		&fileNameInfo);
	if (NT_SUCCESS(code)) {
		LARGE_INTEGER sysTime, localTime;
		KeQuerySystemTimePrecise(&sysTime);
		ExSystemTimeToLocalTime(&sysTime, &localTime);
		TIME_FIELDS time;
		RtlTimeToTimeFields(&localTime, &time);
		DbgPrint("File name: %wZ, IRP_MJ_CLEANUP, Time: %02d/%02d/%04d %02d:%02d:%02d\n",
			&fileNameInfo->Name, time.Day, time.Month, time.Year, time.Hour, time.Minute, time.Second);
		FltReleaseFileNameInformation(fileNameInfo);
	}
	return FLT_PREOP_SUCCESS_NO_CALLBACK;
}

CONST FLT_OPERATION_REGISTRATION Callbacks[] = {
	{
		IRP_MJ_CREATE,
		0,
		PreOperationCreate,
		NULL,
		NULL
	},
	{
		IRP_MJ_CLEANUP,
		0,
		PreOperationDelete,
		NULL,
		NULL
	},
	{
		IRP_MJ_OPERATION_END
	}
};

CONST FLT_REGISTRATION filterPassword = {
	sizeof(FLT_REGISTRATION),
	FLT_REGISTRATION_VERSION,
	0,
	NULL,
	Callbacks,
	UnloadFilterCallback,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL
};

NTSTATUS DriverEntry(_In_ PDRIVER_OBJECT driverObject, _In_ PUNICODE_STRING regPath) {
	UNREFERENCED_PARAMETER(regPath);
	NTSTATUS code = FltRegisterFilter(
		driverObject,
		&filterPassword,
		&hLab09mf
	);

	if (!NT_SUCCESS(code)) {
		return code;
	}

	code = FltStartFiltering(hLab09mf);
	if (!NT_SUCCESS(code)) {
		FltUnregisterFilter(hLab09mf);
	}
	return code;
}