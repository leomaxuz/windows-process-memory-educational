#include <windows.h>
#include <iostream>
#include <tlhelp32.h>

int main() {
    // 1. PID ni aniqlash (Masalan, Notepad yoki Explorer)
    DWORD pid;
    std::cout << "Target PID kiriting: ";
    std::cin >> pid;

    // 2. DLL ning to'liq manzili (64-bitli bo'lishi shart!)
    const char* dllPath = "C:\\proj\\winin\\hook64.dll";

    // 3. Jarayonni ochish
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!hProcess) {
        std::cerr << "Xato: Jarayonni ochib bo'lmadi! (Admin ruxsati bormi?)" << std::endl;
        return 1;
    }

    // 4. Xotiradan joy ajratish (64-bit manzillar bilan)
    LPVOID pLibPath = VirtualAllocEx(hProcess, NULL, strlen(dllPath) + 1, MEM_COMMIT, PAGE_READWRITE);
    
    // 5. DLL yo'lini yozish
    WriteProcessMemory(hProcess, pLibPath, dllPath, strlen(dllPath) + 1, NULL);

    // 6. LoadLibraryA ni masofadan chaqirish
    HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, 
        (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA"), 
        pLibPath, 0, NULL);

    if (hThread) {
        std::cout << "Muvaffaqiyatli: 64-bit DLL inject qilindi!" << std::endl;
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    } else {
        std::cerr << "Xato: Thread yaratib bo'lmadi!" << std::endl;
    }

    CloseHandle(hProcess);
    system("pause");
    return 0;
}
