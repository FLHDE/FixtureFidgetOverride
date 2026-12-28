#include <map>
#include <string>
#include "content.h"
#include "utils.h"
#include "fl_func.h"

#define EXPORT __declspec(dllexport)

DWORD contentStrncpyAddr;

std::map<UINT, std::string> overrides;

FL_FUNC(UINT content_strncpy(LPSTR destination, UINT maxBytes, LPCSTR source), contentStrncpyAddr)

// Copies the fidget script string to the fixture object.
// Here we check if we want to override the fidget script with something else.
UINT CopyFidgetScript_Hook(Fixture &fixture, UINT maxBytes, LPCSTR fidgetScript)
{
    const std::map<UINT, std::string>::const_iterator it = overrides.find(fixture.npc->nickname);
    if (it != overrides.end())
        fidgetScript = it->second.c_str();

    return content_strncpy(fixture.fidget, maxBytes, fidgetScript);
}

struct IDLL
{
    virtual void HandleMessage(int, PVOID) { }
};

extern "C" EXPORT IDLL* CreateInstance(UINT controllerId, LPCSTR name, PVOID params)
{
    #define CONTENT_STRNCPY_OFFSET (0x9F40)
    #define CONTENT_GET_FIDGET_SCRIPT_OFFSET (0xAC92)
    #define CONTENT_COPY_FIDGET_STR_OFFSET (0xAC98)

    DWORD content = (DWORD) GetModuleHandle("content.dll");
    if (!content)
        return NULL;

    contentStrncpyAddr = content + CONTENT_STRNCPY_OFFSET;

    PatchMem(content + CONTENT_GET_FIDGET_SCRIPT_OFFSET, "\x89\xF8\x90", 3); // mov eax, edi
    SetRelPointer(content + CONTENT_COPY_FIDGET_STR_OFFSET + 1, CopyFidgetScript_Hook);

    return new IDLL;
}

extern "C" EXPORT void DestroyInstance(IDLL* instance)
{
    if (instance)
        delete instance;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
        DisableThreadLibraryCalls(hinstDLL);

    return TRUE;
}
