#include <windows.h>
#include <tlhelp32.h>
#include <iostream>

DWORD FP(const wchar_t* n) {
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe{ sizeof(pe) };
    if (Process32FirstW(s, &pe)) do {
        if (_wcsicmp(pe.szExeFile, n) == 0) { CloseHandle(s); return pe.th32ProcessID; }
    } while (Process32NextW(s, &pe));
    CloseHandle(s);
    return 0;
}

int wmain() {
    std::wcout << L"=== ROCKET INJECTOR ===\n";

    DWORD pid = FP(L"cstrike.exe");
    if (!pid) pid = FP(L"hl.exe");
    if (!pid) pid = FP(L"hltv.exe");

    if (!pid) {
        std::wcout << L"[!] Game process not found. Run the game first!\n";
        system("pause");
        return 1;
    }
    std::wcout << L"[+] Found PID: " << pid << L"\n";

    HANDLE h = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!h) {
        std::wcout << L"[!] OpenProcess failed. Run as Administrator!\n";
        system("pause");
        return 1;
    }

    wchar_t dllPath[MAX_PATH];
    GetModuleFileNameW(nullptr, dllPath, MAX_PATH);
    wchar_t* slash = wcsrchr(dllPath, L'\\');
    if (slash) *(slash + 1) = 0;
    wcscat_s(dllPath, L"cheat.dll");

    if (GetFileAttributesW(dllPath) == INVALID_FILE_ATTRIBUTES) {
        std::wcout << L"[!] cheat.dll not found next to injector.exe!\n";
        system("pause");
        return 1;
    }

    std::wcout << L"[+] DLL path: " << dllPath << L"\n";

    SIZE_T sz = (wcslen(dllPath) + 1) * sizeof(wchar_t);
    LPVOID mem = VirtualAllocEx(h, nullptr, sz, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!mem) {
        std::wcout << L"[!] VirtualAllocEx failed!\n";
        system("pause");
        return 1;
    }

    WriteProcessMemory(h, mem, dllPath, sz, nullptr);

    auto ld = (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW");
    HANDLE th = CreateRemoteThread(h, nullptr, 0, ld, mem, 0, nullptr);
    if (!th) {
        std::wcout << L"[!] CreateRemoteThread failed!\n";
        system("pause");
        return 1;
    }
    WaitForSingleObject(th, 5000);

    CloseHandle(th);
    CloseHandle(h);
    std::wcout << L"[+] Injected OK!\n";
    system("pause");
    return 0;
}
