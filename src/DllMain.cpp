#include <Windows.h>
#include <ZenGin/zGothicAPI.h>

BOOL WINAPI DllMain(HMODULE, DWORD reason, LPVOID)
{
	return reason != DLL_PROCESS_ATTACH || GetGameVersion() == Engine_G2A;
}
