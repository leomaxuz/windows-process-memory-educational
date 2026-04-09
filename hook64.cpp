#include <windows.h>

void MakeExplorerGhostly() {
    // 1. Explorer biroz o'ziga kelishi uchun kutamiz
    Sleep(1500);

    // 2. Explorer-ning asosiy oynasini topish (CabinetWClass - bu Provodnik klassi)
    HWND hwndExplorer = FindWindowW(L"CabinetWClass", NULL);

    if (hwndExplorer) {
        // 3. Oynaga "Layered" (qatlamli) uslubini beramiz
        SetWindowLongPtr(hwndExplorer, GWL_EXSTYLE, 
            GetWindowLongPtr(hwndExplorer, GWL_EXSTYLE) | WS_EX_LAYERED);

        // 4. Shaffoflikni o'rnatamiz (0 - ko'rinmas, 255 - to'liq ko'rinadi)
        // 180 - bu taxminan 70% ko'rinish beradi
        SetLayeredWindowAttributes(hwndExplorer, 0, 180, LWA_ALPHA);

        MessageBoxA(NULL, "Explorer shaffof holatga keltirildi!", "LEOMAX HACK", MB_OK | MB_ICONINFORMATION);
    } else {
        // Agar ochiq oyna topilmasa, Taskbar-ni (Shell_TrayWnd) o'zgartirishga urinib ko'ramiz
        HWND hwndTaskbar = FindWindowW(L"Shell_TrayWnd", NULL);
        if (hwndTaskbar) {
             SetWindowLongPtr(hwndTaskbar, GWL_EXSTYLE, 
                GetWindowLongPtr(hwndTaskbar, GWL_EXSTYLE) | WS_EX_LAYERED);
             SetLayeredWindowAttributes(hwndTaskbar, 0, 150, LWA_ALPHA);
             MessageBoxA(NULL, "Vazifalar paneli shaffof qilindi!", "Success", MB_OK);
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID res) {
    if (reason == DLL_PROCESS_ATTACH) {
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)MakeExplorerGhostly, NULL, 0, NULL);
    }
    return TRUE;
}
