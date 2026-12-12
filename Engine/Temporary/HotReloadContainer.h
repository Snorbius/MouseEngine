#pragma once
#include <filesystem>
#include <string>
#include <Windows.h>

using DoubleNumber = float(*)(float aNumber);


class HotReloadContainer
{
public:
    HotReloadContainer() = default;
    ~HotReloadContainer();
    
private:
    std::string path;
    std::filesystem::file_time_type lastModified;
    
    HMODULE dllObject = nullptr;
    
public:
    DoubleNumber func = nullptr;
    
    void LoadDll(std::string aPath);
    void ReloadDll() { if (std::filesystem::last_write_time(path) != lastModified) LoadDll(path); }
};
