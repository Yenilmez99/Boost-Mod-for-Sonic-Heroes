#include "config.hpp"

#include <filesystem>
#include <fstream>

#include "nlohmann/json.hpp"

Settings settings;

void GetSettings(HMODULE& dllHModule) {

    char dllPathStr[MAX_PATH];

    // get dlls full path (example: C:\Mods\MyMod\mydll.dll)
    GetModuleFileNameA(dllHModule, dllPathStr, MAX_PATH);

    // change it and find config files path
    std::filesystem::path DllPath(dllPathStr);
    std::filesystem::path ConfigFilePath = DllPath.parent_path().parent_path().parent_path() / "User/Mods/sonicheroes.mechanic.boostforsh/Config.json";

    std::ifstream ConfigFile(ConfigFilePath);

    if (ConfigFile.is_open()) {
        try {
            nlohmann::json ConfigData;
            ConfigFile >> ConfigData;

            settings.Boost_Rings_Color_Intensity = ConfigData.value("Boost_Rings_Color_Intensity", 5);
            settings.Boost_Rings_Frequency = ConfigData.value("Boost_Rings_Frequency", 5);
            settings.Maximum_Velocity = ConfigData.value("Maximum_Velocity", 15.0f);
            settings.In_How_Many_Second = ConfigData.value("In_How_Many_Second", 2.0f);
            if (settings.In_How_Many_Second <= 0.0f) settings.In_How_Many_Second = 2.0f;
            settings.Boost_For_All = ConfigData.value("Boost_For_All", true);
            settings.Limited_Boost = ConfigData.value("Limited_Boost", false);
            settings.Boost_Rings = ConfigData.value("Boost_Rings", false);

            struct KeyEntry {std::string name; int index; };
            std::vector<KeyEntry> controllerKeyMap = {
            { "XBOX360_Controller_Key_A", 0 },
            { "XBOX360_Controller_Key_B", 1 },
            { "XBOX360_Controller_Key_X", 2 },
            { "XBOX360_Controller_Key_Y", 3 },
            { "XBOX360_Controller_Key_LB", 4 },
            { "XBOX360_Controller_Key_RB", 5 },
            { "XBOX360_Controller_Key_BACK", 6 },
            { "XBOX360_Controller_Key_START", 7 },
            { "XBOX360_Controller_Key_LS", 8 },
            { "XBOX360_Controller_Key_RS", 9 }
            };

            std::string keyStr = ConfigData.value("Boost_Controller_Key", "XBOX360_Controller_Key_RB");
            for (int i = 0; i < controllerKeyMap.size(); ++i) {
                if (controllerKeyMap[i].name.compare(keyStr) == 0) {
                    settings.Boost_Controller_Key = controllerKeyMap[i].index;
                    break;
                }
            }

        }
        catch (const nlohmann::json::exception&) {
        }

    }

}