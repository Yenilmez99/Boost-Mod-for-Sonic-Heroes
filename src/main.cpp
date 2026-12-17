#include <cmath>
#include <windows.h>

#include "MinHook.h"

#include "helper.hpp"

typedef void(__thiscall* TObjTeamExec_t)(void* thisPtr);
TObjTeamExec_t orginalTObjTeamExec = nullptr;
typedef void(__cdecl* DashRing)(int characterNo);
DashRing SpawnDashRing = (DashRing)0x00630A10;
typedef void(__cdecl* RocketJump)(int characterNo);
RocketJump SpawnRocketJump = (RocketJump)0x00639F20;


bool BoostStatus = false;
const unsigned int JumpBack = 0x0063A6F1, JumpBack2 = 0x0063A6FF;
__declspec(naked) void newCompare() {
    __asm {

        cmp BoostStatus, 0x01
        je goJumpBack2

        cmp ax, 0x0007
        je goJumpBack2
        cmp ax, 0x000F
        je goJumpBack2

        goJumpBack :
        jmp dword ptr[JumpBack]
        goJumpBack2 :
        jmp dword ptr[JumpBack2]
    }
}

float Constant = 0,     AddConstant = 0,    MultiplicationConstant = 0;
int FrameCounter = -1;
bool RocketJumpCleared = true;
Settings ConfigSettings;
void BoostLogic() {

    BoostStatus = false;
    if (!isKeyPressed(ConfigSettings.Boost_Controller_Key)) {
        RocketJumpCleared = true;
        return; 
    }

    volatile uintptr_t& RoleBase = *reinterpret_cast<volatile uintptr_t*>(0x00A4C268);
    volatile uint8_t& Role = *reinterpret_cast<uint8_t*>(RoleBase + 0x3B);

    volatile uintptr_t& CharacterBase = reinterpret_cast<volatile uintptr_t*>(0x00A4B1B0)[Role];
    volatile float& Velocity = *reinterpret_cast<volatile float*>(CharacterBase + 0x108);

    if (Velocity <= 0.0f) {
        RocketJumpCleared = true;
        return;
    }

    if (!ConfigSettings.Boost_For_All && Role != 0) return;

    if (ConfigSettings.Limited_Boost) {
        volatile float& TeamBlastBar = *reinterpret_cast<volatile float*>(0x009DD72C);
        if (TeamBlastBar <= 0.0f) {
            TeamBlastBar = 0.0f;
            return;
        }

        TeamBlastBar -= 0.1f;

        volatile uint8_t& TeamBlastState = *reinterpret_cast<volatile uint8_t*>(0x009DD73C);
        if (TeamBlastState == 1) TeamBlastState = 0;

    }

    FrameCounter++;
    if (FrameCounter >= ConfigSettings.Boost_Rings_Frequency && ConfigSettings.Boost_Rings) {
        FrameCounter = -1;

        for (int i = 0; i < ConfigSettings.Boost_Rings_Color_Intensity; i++) {
            SpawnDashRing(Role);
        }

    }

    BoostStatus = true;
    if (RocketJumpCleared) {
        SpawnRocketJump(Role);
        PlayCustomADX("Boost.adx");
    }
    RocketJumpCleared = false;

    if (Velocity >= ConfigSettings.Maximum_Velocity) return;

    Velocity += AddConstant + sqrtf(Velocity) * MultiplicationConstant;

    return;
}

void __fastcall TObjTeamExecNew(void* thisPtr, void* /*edx register wont be used*/) {
    orginalTObjTeamExec(thisPtr);
    BoostLogic();
}

DWORD WINAPI MainCore(LPVOID lpParam) {
    HMODULE myHModule = reinterpret_cast<HMODULE>(lpParam);

    GetSettings(myHModule, ConfigSettings);
    Constant = ConfigSettings.Maximum_Velocity / (ConfigSettings.In_How_Many_Second * ConfigSettings.In_How_Many_Second);
    AddConstant = Constant * 0.000256f; // 60fps = 0.016 microsecond so fps^2 = 0.000256
    MultiplicationConstant = sqrtf(Constant) * 0.032f;

    MH_STATUS mhStatus = MH_Initialize();
    if (mhStatus != MH_OK && mhStatus != MH_ERROR_ALREADY_INITIALIZED)
        return 0;

    MH_CreateHook(reinterpret_cast<LPVOID>(0x005B10E0), reinterpret_cast<LPVOID>(&TObjTeamExecNew), reinterpret_cast<LPVOID*>(&orginalTObjTeamExec));

    // Active to Hooks
    DWORD oldprotect;
    VirtualProtect((LPVOID)0x0063A6E5, 0x12, PAGE_EXECUTE_READWRITE, &oldprotect);
    unsigned char* patchAddr = (unsigned char*)0x0063A6E5;
    patchAddr[0] = 0xE9;
    *(int*)(patchAddr + 1) = (int)((unsigned int)&newCompare - ((unsigned int)patchAddr + 5));
    VirtualProtect((LPVOID)0x0063A6E5, 0x12, oldprotect, &oldprotect);
    MH_EnableHook(MH_ALL_HOOKS);

    // Stuck Loop
    while (!(GetAsyncKeyState(VK_F1)&0x1)) {
        Sleep(100);
    }

    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();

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