#pragma once

#include <windows.h>

struct Settings {
    int Boost_Controller_Key = 5;
    int Boost_Rings_Color_Intensity = 5;
    int Boost_Rings_Frequency = 5;
    float Maximum_Velocity = 15.0f;
    float In_How_Many_Second = 2.0f;
    bool Boost_For_All = true;
    bool Limited_Boost = false;
    bool Boost_Rings = false;
};

extern Settings settings;

void GetSettings(HMODULE& dllHModule);