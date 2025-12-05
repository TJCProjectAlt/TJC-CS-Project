#include "pch.h"
#include "mem.h"

HMODULE DLLhModule = nullptr;

const uintptr_t moduleBase = (uintptr_t)GetModuleHandle(L"barony.exe");

const uintptr_t selectionMenu = (uintptr_t)(moduleBase + 0x869412); // 0x140869414

const uintptr_t sendToServer = (uintptr_t)(moduleBase + 0x86A067); // 0x14086A067

bool patchToggle = false;


// Actions we perform when this is used
DWORD WINAPI HackThread(LPVOID lpReserved)
{
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);

    std::cout << "==== DLC Unlocker attached! ====\n\n";
    std::cout << "Press Numpad 0 to toggle the patch.\nPress DEL to kill.\n\n";



    while (true)
    {
        if (GetAsyncKeyState(VK_NUMPAD0) & 1)
        {
            patchToggle = !patchToggle;

            if (patchToggle)
            {
                mem::Patch(((BYTE*)selectionMenu), (BYTE*)("\xEB"), 1);
                mem::Nop((BYTE*)sendToServer,1);
                mem::Patch(((BYTE*)sendToServer+1), (BYTE*)("\xE9"), 1);
            }
            else
            {
                mem::Patch(((BYTE*)selectionMenu), (BYTE*)("\x74"), 1);
                mem::Patch(((BYTE*)sendToServer), (BYTE*)("\x0F\x84"), 2);
            }
        }
        if (GetAsyncKeyState(VK_DELETE) & 1)
            break;
        Sleep(25);
    }

    /* 
    =CLEAN UP=
    Free everything, and detach DLL from module. */

    fclose(f);
    FreeConsole();
    FreeLibraryAndExitThread(DLLhModule, 0);
    return 0;
}


// DLL entry

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    {
        DLLhModule = hModule;
        DisableThreadLibraryCalls(hModule);
        CloseHandle(CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)HackThread, hModule, 0, nullptr)); // Create our thread and close when done
        break;
    }
    case DLL_THREAD_ATTACH:
        break;
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

