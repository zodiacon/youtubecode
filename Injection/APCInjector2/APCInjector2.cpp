// APCInjector2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <Windows.h>
#include <stdio.h>
#include <vector>
#include <TlHelp32.h>

int main(int argc, const char* argv[]) {
	if (argc < 3) {
		printf("Usage: Injector <tid> <dllpath>\n");
		return 0;
	}

	auto tid = atoi(argv[1]);
	HANDLE hThread = OpenThread(THREAD_SET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
	if (!hThread) {
		printf("Error: %u\n", GetLastError());
		return 1;
	}
	auto pid = GetProcessIdOfThread(hThread);

	HANDLE hProcess = OpenProcess(PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, pid);
	if (!hProcess) {
		printf("Error opening process (%u)\n", GetLastError());
		return 1;
	}

	auto p = VirtualAllocEx(hProcess, nullptr, 1 << 12, MEM_COMMIT | MEM_RESERVE,
		PAGE_READWRITE);

	WriteProcessMemory(hProcess, p, argv[2], strlen(argv[2]) + 1, nullptr);

	QueueUserAPC2((PAPCFUNC)GetProcAddress(GetModuleHandle(L"kernel32"),
		"LoadLibraryA"), hThread, (ULONG_PTR)p, QUEUE_USER_APC_FLAGS_SPECIAL_USER_APC);
	CloseHandle(hThread);
	CloseHandle(hProcess);

	return 0;
}
