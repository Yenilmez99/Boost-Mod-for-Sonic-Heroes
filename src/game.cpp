#include "game.hpp"

#include "addresses.hpp"

#include <cstdint>
#include <dinput.h>

DashRing SpawnDashRing = (DashRing)addr::Spawn_DashRing;
RocketJump SpawnRocketJump = (RocketJump)addr::Spawn_RocketJump;

bool isKeyPressed(int controller_key) {
    volatile uint8_t& CKey = *reinterpret_cast<volatile uint8_t*>(addr::C_Key);
    volatile DIJOYSTATE2& dInputJoystickState = *reinterpret_cast<volatile DIJOYSTATE2*>(addr::Joystick_State);
    return (CKey > 0 || dInputJoystickState.rgbButtons[controller_key] > 0);
}


void PlayCustomADX(const char* fileName) {
    // BGMTask[1] is the second channel if doesnt interrupt background music on BGMTask[0]
    char* bgmTask1 = *(char**)(addr::BgmTask + offs::BgmTaskSlot[0]);
    if (!bgmTask1 || !fileName) return;

    // the work TObjBGM::SetFileName make
    memset(bgmTask1 + offs::BgmFileName[0], 0, 32);
    strcpy_s(bgmTask1 + offs::BgmFileName[0], 32, fileName);

    // TObjBGM::Play(int a1@<edi>)
    __asm {
        push edi
        mov edi, bgmTask1
        call addr::TObjBGM_Play
        pop edi
    }
}

unsigned char getRole() {
    return *(unsigned char*)(*(uintptr_t*)addr::Role_Base + offs::Role[0]);
}

float* getVelocity() {
    return (float*)(*(uintptr_t*)(addr::Character_Base_Array + getRole() * 4) + offs::Velocity[0]);
}
