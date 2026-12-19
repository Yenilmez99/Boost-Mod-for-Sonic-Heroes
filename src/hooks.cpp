#include "hooks.hpp"

#include "addresses.hpp"
#include "boost.hpp"

#include <cstring>
#include <windows.h>
#include "MinHook.h"


typedef void(__thiscall* TObjTeamExec_t)(void* thisPtr);
TObjTeamExec_t orginalTObjTeamExec = nullptr;
void __fastcall TObjTeamExecNew(void* thisPtr, void* /*edx register wont be used*/) {
    orginalTObjTeamExec(thisPtr);
    BoostLogic();
}

__declspec(naked) static void newCompare() {
    __asm {

        cmp isBoosting, 0x01
        je goJumpBack2

        cmp ax, 0x0007
        je goJumpBack2
        cmp ax, 0x000F
        je goJumpBack2

        goJumpBack :
        jmp dword ptr[addr::newCompare_JumpBack1]
        goJumpBack2 :
        jmp dword ptr[addr::newCompare_JumpBack2]
    }
}

unsigned char orgCode[0x12] = {};
unsigned char* patchAddr = (unsigned char*)addr::BoostCheck_Patch;
bool hook_init() {
    MH_STATUS mhStatus = MH_Initialize();
    if (mhStatus != MH_OK && mhStatus != MH_ERROR_ALREADY_INITIALIZED)
        return false;

    MH_CreateHook(reinterpret_cast<LPVOID>(addr::TObjTeam_Exec), reinterpret_cast<LPVOID>(&TObjTeamExecNew), reinterpret_cast<LPVOID*>(&orginalTObjTeamExec));

    // Active to Hooks
    DWORD oldprotect;
    VirtualProtect((LPVOID)addr::BoostCheck_Patch, 0x12, PAGE_EXECUTE_READWRITE, &oldprotect);
    memcpy(orgCode, patchAddr, 0x12);
    patchAddr[0] = 0xE9;
    *(int*)(patchAddr + 1) = (int)((unsigned int)&newCompare - ((unsigned int)patchAddr + 5));
    VirtualProtect((LPVOID)addr::BoostCheck_Patch, 0x12, oldprotect, &oldprotect);
    MH_EnableHook(MH_ALL_HOOKS);

    return true;
}

bool hook_terminate() {
    // remove patch
    DWORD oldprotect;
    VirtualProtect((LPVOID)addr::BoostCheck_Patch, 0x12, PAGE_EXECUTE_READWRITE, &oldprotect);
    memcpy(patchAddr, orgCode, 0x12);
    VirtualProtect((LPVOID)addr::BoostCheck_Patch, 0x12, oldprotect, &oldprotect);

    MH_DisableHook(MH_ALL_HOOKS);
    MH_Uninitialize();

    return true;
}