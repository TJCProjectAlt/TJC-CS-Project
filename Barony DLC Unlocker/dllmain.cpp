// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "mem.h"

HMODULE hModule = nullptr;

const uintptr_t moduleBase = (uintptr_t)GetModuleHandle(L"barony.exe");

const uintptr_t selectionMenu = (uintptr_t)(moduleBase + 0x869412); // 0x140869414

const uintptr_t sendToServer = (uintptr_t)(moduleBase + 0x86A067); // 0x14086A067

bool patchToggle = false;

DWORD WINAPI HackThread(LPVOID lpReserved)
{
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);

    std::cout << "\t==== DLC Unlocker attached! ====\n\n";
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
    }

    fclose(f);
    FreeConsole();
    FreeLibraryAndExitThread(hModule, 0);
    return 0;
}


BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    {
        DisableThreadLibraryCalls(hModule);
        //HANDLE hThread = nullptr;
        CloseHandle(CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)HackThread, hModule, 0, nullptr));
    }
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

