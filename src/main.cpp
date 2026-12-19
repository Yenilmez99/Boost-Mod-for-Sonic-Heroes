#include <cmath>
#include <windows.h>

#include "config.hpp"
#include "hooks.hpp"
#include "boost.hpp"

DWORD WINAPI MainCore(LPVOID lpParam) {
    HMODULE myHModule = reinterpret_cast<HMODULE>(lpParam);

    GetSettings(myHModule);
    const float constant = settings.Maximum_Velocity / (settings.In_How_Many_Second * settings.In_How_Many_Second);
    state_boost.accelLinear = constant *  0.000256f; // 60fps = 0.016 microsecond so fps^2 = 0.000256
    state_boost.accelSqrt = sqrtf(constant) * 0.032f;

    hook_init();

    // Stuck Loop
    while (!(GetAsyncKeyState(VK_F1)&0x1)) {
        Sleep(100);
    }

    hook_terminate();

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call)
    {
	case DLL_PROCESS_ATTACH:
    {
        HANDLE hThread = CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)MainCore, hModule, 0, nullptr);
        if (hThread != nullptr) CloseHandle(hThread);
        break;
    }
	case DLL_PROCESS_DETACH:
		break;
	case DLL_THREAD_ATTACH:
		break;
	case DLL_THREAD_DETACH:
		break;
	}
	return TRUE;
}