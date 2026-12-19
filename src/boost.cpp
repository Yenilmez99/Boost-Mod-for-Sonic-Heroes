#include "boost.hpp"

#include "addresses.hpp"
#include "config.hpp"
#include "game.hpp"
#include <cmath>

BoostState state_boost;
bool isBoosting = false;

static void reset_boost_state() {
    isBoosting = false;
    state_boost.RocketJumpReady = true;
}
static bool consume_team_blast() {
    if (!settings.Limited_Boost) return true; // if limited boost is not opened, this function always returns true

    volatile float& tb_bar = *((volatile float*)addr::TeamBlast_Bar);
    if (tb_bar <= 0.0f) {
        tb_bar = 0.0f;
        return false;
    }

    tb_bar -= 0.1f;
    volatile unsigned char& tb_state = *((volatile unsigned char*)addr::TeamBlast_State);
    if (tb_state == 1) tb_state = 0;
    return true;
}
static void spawn_boost_rings() {
    if (!settings.Boost_Rings) return;
    if (++state_boost.frameCounter < settings.Boost_Rings_Frequency) return;

    state_boost.frameCounter = -1;
    for (int i = 0; i < settings.Boost_Rings_Color_Intensity; ++i) SpawnDashRing(getRole());
}

void BoostLogic() {
    if (!isKeyPressed(settings.Boost_Controller_Key)) {
        reset_boost_state();
        return;
    }

    volatile float* velocity = getVelocity();
    if (!velocity || *velocity <= 0.0f) {
        reset_boost_state();
        return;
    }

    if (!settings.Boost_For_All && getRole() != 0) {
        reset_boost_state();
        return;
    }

    if (!consume_team_blast()) {
        reset_boost_state();
        return;
    }

    spawn_boost_rings();
    isBoosting = true;
    if (state_boost.RocketJumpReady) {
        SpawnRocketJump(getRole());
        PlayCustomADX("Boost.adx");
        state_boost.RocketJumpReady = false;
    }

    if (*velocity < settings.Maximum_Velocity) {
        *velocity += state_boost.accelLinear + sqrtf(*velocity) * state_boost.accelSqrt;
    }
}