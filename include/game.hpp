#pragma once

typedef void(__cdecl* DashRing)(int characterNo);
extern DashRing SpawnDashRing;
typedef void(__cdecl* RocketJump)(int characterNo);
extern RocketJump SpawnRocketJump;

bool isKeyPressed(int controller_key);
void PlayCustomADX(const char* fileName);

unsigned char getRole();
float* getVelocity();