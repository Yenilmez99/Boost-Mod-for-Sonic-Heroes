#pragma once

struct BoostState {
    float accelLinear = 0.0f;
    float accelSqrt = 0.0f;
    int frameCounter = -1;
    bool RocketJumpReady = true;
};

extern BoostState state_boost;
extern bool isBoosting;
void BoostLogic();