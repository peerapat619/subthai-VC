#include <windows.h>

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef long HRESULT;
typedef int BOOL;

#ifndef WINAPI
#define WINAPI __stdcall
#endif

#define D3D_SDK_VERSION 120
#define D3DADAPTER_DEFAULT 0
#define D3DDEVTYPE_HAL 1
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x00000020
#define D3DFMT_UNKNOWN 0
#define D3DSWAPEFFECT_DISCARD 1
#define D3DPRESENT_INTERVAL_IMMEDIATE 0x80000000

struct D3DPRESENT_PARAMETERS8 {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    UINT BackBufferFormat;
    UINT BackBufferCount;
    UINT MultiSampleType;
    UINT SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    UINT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT FullScreen_PresentationInterval;
};

struct IDirect3DDevice8;

struct IDirect3D8Vtbl {
    HRESULT (WINAPI *QueryInterface)(void*, const void*, void**);
    ULONG (WINAPI *AddRef)(void*);
    ULONG (WINAPI *Release)(void*);
    HRESULT (WINAPI *RegisterSoftwareDevice)(void*, void*);
    UINT (WINAPI *GetAdapterCount)(void*);
    HRESULT (WINAPI *GetAdapterIdentifier)(void*, UINT, DWORD, void*);
    UINT (WINAPI *GetAdapterModeCount)(void*, UINT);
    HRESULT (WINAPI *EnumAdapterModes)(void*, UINT, UINT, void*);
    HRESULT (WINAPI *GetAdapterDisplayMode)(void*, UINT, void*);
    HRESULT (WINAPI *CheckDeviceType)(void*, UINT, UINT, UINT, UINT, BOOL);
    HRESULT (WINAPI *CheckDeviceFormat)(void*, UINT, UINT, UINT, DWORD, UINT, UINT);
    HRESULT (WINAPI *CheckDeviceMultiSampleType)(void*, UINT, UINT, UINT, BOOL, UINT);
    HRESULT (WINAPI *CheckDepthStencilMatch)(void*, UINT, UINT, UINT, UINT, UINT);
    HRESULT (WINAPI *GetDeviceCaps)(void*, UINT, UINT, void*);
    void* (WINAPI *GetAdapterMonitor)(void*, UINT);
    HRESULT (WINAPI *CreateDevice)(void*, UINT, UINT, HWND, DWORD, D3DPRESENT_PARAMETERS8*, IDirect3DDevice8**);
};

struct IDirect3D8 {
    IDirect3D8Vtbl* lpVtbl;
};

typedef IDirect3D8* (WINAPI *Direct3DCreate8Fn)(UINT);
typedef HRESULT (WINAPI *PresentFn)(IDirect3DDevice8*, const RECT*, const RECT*, HWND, const void*);

static PresentFn g_originalPresent = 0;
static double g_frameSeconds = 1.0 / 60.0;
static LARGE_INTEGER g_frequency;
static LARGE_INTEGER g_lastFrame;
static CRITICAL_SECTION g_frameLock;
static bool g_hooked = false;

static double SecondsBetween(const LARGE_INTEGER& a, const LARGE_INTEGER& b) {
    return static_cast<double>(a.QuadPart - b.QuadPart) / static_cast<double>(g_frequency.QuadPart);
}

static void LimitFrameRate() {
    EnterCriticalSection(&g_frameLock);

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);

    if (g_lastFrame.QuadPart != 0) {
        double elapsed = SecondsBetween(now, g_lastFrame);
        while (elapsed < g_frameSeconds) {
            DWORD sleepMs = static_cast<DWORD>((g_frameSeconds - elapsed) * 1000.0);
            if (sleepMs > 1) {
                Sleep(sleepMs - 1);
            } else {
                Sleep(0);
            }
            QueryPerformanceCounter(&now);
            elapsed = SecondsBetween(now, g_lastFrame);
        }
    }

    g_lastFrame = now;
    LeaveCriticalSection(&g_frameLock);
}

static HRESULT WINAPI PresentHook(IDirect3DDevice8* device, const RECT* sourceRect, const RECT* destRect, HWND destWindowOverride, const void* dirtyRegion) {
    LimitFrameRate();
    return g_originalPresent(device, sourceRect, destRect, destWindowOverride, dirtyRegion);
}

static int ReadLimitFromIni() {
    char path[MAX_PATH];
    GetModuleFileNameA(GetModuleHandleA(0), path, MAX_PATH);

    char* slash = path;
    for (char* p = path; *p; ++p) {
        if (*p == '\\' || *p == '/') {
            slash = p + 1;
        }
    }
    *slash = '\0';
    lstrcatA(path, "ThaiVCFont.ini");

    int enabled = GetPrivateProfileIntA("fps_limit", "enabled", 1, path);
    if (!enabled) {
        return 0;
    }

    int fps = GetPrivateProfileIntA("fps_limit", "fps", 60, path);
    if (fps < 15) fps = 15;
    if (fps > 240) fps = 240;
    return fps;
}

static LRESULT CALLBACK DummyWndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    return DefWindowProcA(hwnd, msg, wparam, lparam);
}

static HWND CreateDummyWindow(HINSTANCE instance) {
    WNDCLASSA wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = DummyWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = "VCFPSLimit60DummyWindow";
    RegisterClassA(&wc);
    return CreateWindowA(wc.lpszClassName, wc.lpszClassName, WS_OVERLAPPEDWINDOW, 0, 0, 64, 64, 0, 0, instance, 0);
}

static bool HookD3D8Present(HINSTANCE instance) {
    HMODULE d3d8 = GetModuleHandleA("d3d8.dll");
    if (!d3d8) {
        d3d8 = LoadLibraryA("d3d8.dll");
    }
    if (!d3d8) {
        return false;
    }

    Direct3DCreate8Fn createD3D = reinterpret_cast<Direct3DCreate8Fn>(GetProcAddress(d3d8, "Direct3DCreate8"));
    if (!createD3D) {
        return false;
    }

    HWND hwnd = CreateDummyWindow(instance);
    if (!hwnd) {
        return false;
    }

    IDirect3D8* direct3D = createD3D(D3D_SDK_VERSION);
    if (!direct3D) {
        DestroyWindow(hwnd);
        return false;
    }

    D3DPRESENT_PARAMETERS8 pp;
    ZeroMemory(&pp, sizeof(pp));
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferFormat = D3DFMT_UNKNOWN;
    pp.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    pp.hDeviceWindow = hwnd;

    IDirect3DDevice8* device = 0;
    HRESULT hr = direct3D->lpVtbl->CreateDevice(direct3D, D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &device);
    if (hr < 0 || !device) {
        direct3D->lpVtbl->Release(direct3D);
        DestroyWindow(hwnd);
        return false;
    }

    void*** deviceObject = reinterpret_cast<void***>(device);
    void** vtable = *deviceObject;
    DWORD oldProtect = 0;
    if (!VirtualProtect(&vtable[15], sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProtect)) {
        reinterpret_cast<IUnknown*>(device)->Release();
        direct3D->lpVtbl->Release(direct3D);
        DestroyWindow(hwnd);
        return false;
    }

    g_originalPresent = reinterpret_cast<PresentFn>(vtable[15]);
    vtable[15] = reinterpret_cast<void*>(&PresentHook);
    VirtualProtect(&vtable[15], sizeof(void*), oldProtect, &oldProtect);
    FlushInstructionCache(GetCurrentProcess(), &vtable[15], sizeof(void*));

    reinterpret_cast<IUnknown*>(device)->Release();
    direct3D->lpVtbl->Release(direct3D);
    DestroyWindow(hwnd);
    return true;
}

static DWORD WINAPI InitThread(void* param) {
    HINSTANCE instance = static_cast<HINSTANCE>(param);
    int fps = ReadLimitFromIni();
    if (fps <= 0) {
        return 0;
    }

    g_frameSeconds = 1.0 / static_cast<double>(fps);
    QueryPerformanceFrequency(&g_frequency);
    QueryPerformanceCounter(&g_lastFrame);
    InitializeCriticalSection(&g_frameLock);
    timeBeginPeriod(1);

    for (int i = 0; i < 300 && !g_hooked; ++i) {
        g_hooked = HookD3D8Present(instance);
        if (!g_hooked) {
            Sleep(100);
        }
    }

    return 0;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        HANDLE thread = CreateThread(0, 0, InitThread, instance, 0, 0);
        if (thread) {
            CloseHandle(thread);
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        timeEndPeriod(1);
    }
    return TRUE;
}
