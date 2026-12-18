#include <windows.h>
#include <tlhelp32.h>
#include <iostream>

DWORD FP(const wchar_t* n) {
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe{ sizeof(pe) };
    if (Process32FirstW(s, &pe)) do {
        if (_wcsicmp(pe.szExeFile, n) == 0) { CloseHandle(s); return pe.th32ProcessID; }
    } while (Process32NextW(s, &pe));
    CloseHandle(s); return 0;
}

int wmain() {
    DWORD pid = FP(L"hl.exe");
    if (!pid) { std::wcout << L"hl.exe not found\n"; return 1; }
    HANDLE h = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!h) { std::wcout << L"OpenProcess failed\n"; return 1; }

    const wchar_t* dll = L"cheat.dll";
    SIZE_T sz = (wcslen(dll) + 1) * sizeof(wchar_t);
    LPVOID mem = VirtualAllocEx(h, nullptr, sz, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    WriteProcessMemory(h, mem, dll, sz, nullptr);

    auto ld = (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW");
    HANDLE th = CreateRemoteThread(h, nullptr, 0, ld, mem, 0, nullptr);
    WaitForSingleObject(th, 5000);

    CloseHandle(th); CloseHandle(h);
    std::wcout << L"Injected OK\n";
    return 0;
}
