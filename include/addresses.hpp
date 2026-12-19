#pragma once

#include <cstddef>
#include <cstdint>
#include <array>

namespace addr {

    constexpr uintptr_t C_Key                       = 0x00A2FA36;
    constexpr uintptr_t Joystick_State              = 0x00A2FB08;
    
    constexpr uintptr_t BgmTask                     = 0x00A7785C; // IsndADX::BGMTask (BGMTask[1] = +4)
    constexpr uintptr_t TObjBGM_Play                = 0x0043F270; // TObjBGM::Play
    
    constexpr uintptr_t TObjTeam_Exec               = 0x005B10E0;
    constexpr uintptr_t Spawn_DashRing              = 0x00630A10;
    constexpr uintptr_t Spawn_RocketJump            = 0x00639F20;

    constexpr uintptr_t BoostCheck_Patch            = 0x0063A6E5;
    constexpr uintptr_t newCompare_JumpBack1        = 0x0063A6F1;
    constexpr uintptr_t newCompare_JumpBack2        = 0x0063A6FF;
    
    constexpr uintptr_t Role_Base                   = 0x00A4C268;
    constexpr uintptr_t Character_Base_Array        = 0x00A4B1B0;
    constexpr uintptr_t TeamBlast_Bar               = 0x009DD72C;
    constexpr uintptr_t TeamBlast_State             = 0x009DD73C;

}

namespace offs {
    constexpr std::array<ptrdiff_t, 1> Role         = { 0x3B };
    constexpr std::array<ptrdiff_t, 1> Velocity     = { 0x108 };
    constexpr std::array<ptrdiff_t, 1> BgmFileName  = { 0x154 };
    constexpr std::array<ptrdiff_t, 1> BgmTaskSlot  = { 0x04 };
}