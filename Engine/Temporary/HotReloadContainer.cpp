#include "HotReloadContainer.h"

#include <thread>

#include "../LogManager.h"

HotReloadContainer::~HotReloadContainer()
{
    if (dllObject == nullptr)
        return;
    
    FreeLibrary(dllObject);
    dllObject = nullptr;
}

void HotReloadContainer::LoadDll(std::string aPath)
{
    if (!std::filesystem::exists(aPath) || std::filesystem::file_size(aPath) <= 0)
    {
        MouseLogs::print_warning(std::format("Could not find {}", aPath));
        return;
    }
    
    static int reloadCount = 0;
    std::string tempPath = aPath.substr(0, aPath.length() - 4) + "_temp" + std::to_string(reloadCount++) + ".dll";
    std::error_code ec;
    std::filesystem::copy_file(aPath, tempPath, std::filesystem::copy_options::overwrite_existing, ec);
    if (ec.value() != 0)
    {
        MouseLogs::print_warning("Something went wrong.......");
        return;
    }
    
    if (dllObject)
    {
        FreeLibrary(dllObject);
    }
    
    dllObject = LoadLibraryA(tempPath.c_str());
    
    if (dllObject == nullptr)
    {
        MouseLogs::print_error("Could not load dll.");
        MouseLogs::print_error(std::to_string(GetLastError()));
        return;
    }
    
    func = (DoubleNumber)GetProcAddress(dllObject, "DoubleNumber");
    path = aPath;
    lastModified = std::filesystem::last_write_time(aPath);
    
    MouseLogs::print_debug("\n\nDLL HAS BEEN RELOADED!!!\n\n");
}
