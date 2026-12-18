#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Minimal no-op IMM32 stub for Xbox UWP AppContainer where imm32.dll is absent.
// Prevents JNA / System.loadLibrary crashes from 1.12.2 mods (e.g. Universal Tweaks IME blocker).

using HIMC_STUB = HANDLE;

extern "C" {

__declspec(dllexport) HIMC_STUB WINAPI ImmGetContext(HWND) { return nullptr; }
__declspec(dllexport) HIMC_STUB WINAPI ImmAssociateContext(HWND, HIMC_STUB) { return nullptr; }
__declspec(dllexport) BOOL WINAPI ImmAssociateContextEx(HWND, HIMC_STUB, DWORD) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmReleaseContext(HWND, HIMC_STUB) { return TRUE; }
__declspec(dllexport) HIMC_STUB WINAPI ImmCreateContext(void) { return nullptr; }
__declspec(dllexport) BOOL WINAPI ImmDestroyContext(HIMC_STUB) { return TRUE; }
__declspec(dllexport) BOOL WINAPI ImmGetOpenStatus(HIMC_STUB) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmSetOpenStatus(HIMC_STUB, BOOL) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmGetConversionStatus(HIMC_STUB, LPDWORD, LPDWORD) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmSetConversionStatus(HIMC_STUB, DWORD, DWORD) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmNotifyIME(HIMC_STUB, DWORD, DWORD, DWORD) { return FALSE; }
__declspec(dllexport) LONG WINAPI ImmGetCompositionStringA(HIMC_STUB, DWORD, LPVOID, DWORD) { return 0; }
__declspec(dllexport) LONG WINAPI ImmGetCompositionStringW(HIMC_STUB, DWORD, LPVOID, DWORD) { return 0; }
__declspec(dllexport) BOOL WINAPI ImmSetCompositionWindow(HIMC_STUB, LPVOID) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmSetCandidateWindow(HIMC_STUB, LPVOID) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmSetCompositionFontA(HIMC_STUB, LPVOID) { return FALSE; }
__declspec(dllexport) BOOL WINAPI ImmSetCompositionFontW(HIMC_STUB, LPVOID) { return FALSE; }
__declspec(dllexport) HWND WINAPI ImmGetDefaultIMEWnd(HWND) { return nullptr; }
__declspec(dllexport) BOOL WINAPI ImmDisableIME(DWORD) { return TRUE; }
__declspec(dllexport) BOOL WINAPI ImmDisableTextFrameService(DWORD) { return TRUE; }

} // extern "C"

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID) {
    return TRUE;
}
