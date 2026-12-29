/* win32_vast.c - v0.1 - public domain data structures - nickscha 2026

LICENSE

  Placed in the public domain and also MIT licensed.
  See end of file for detailed license information.

*/

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h" /* Basic types (u8, u32, ...)    */
#include "vast.h"
#include "vast_string_builder.h"
#include "vast_opengl_loader.h"

/* Unfortunaly "modern" compilers sometimes inject memset intrinsics in the generated code
 * even if the application does not call memset and even with -fno-builtin, ... set.
 * Therefore we have to provide our own memset function.
 */
#ifdef _MSC_VER
#pragma function(memset)
#endif
void *memset(void *dest, i32 c, u32 count)
{
  s8 *bytes = (s8 *)dest;
  while (count--)
  {
    *bytes++ = (s8)c;
  }
  return dest;
}

/* #############################################################################
 * # [SECTION] Force Discrete GPU
 * #############################################################################
 */
__declspec(dllexport) u32 NvOptimusEnablement = 0x00000001;         /* NVIDIA Force discrete GPU */
__declspec(dllexport) i32 AmdPowerXpressRequestHighPerformance = 1; /* AMD Force discrete GPU    */

/* #############################################################################
 * # [SECTION] Win32 64 bit types
 * #############################################################################
 */
#if __STDC_VERSION__ >= 199901L
typedef long long i64;
typedef unsigned long long u64;
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wlong-long"
typedef long long i64;
typedef unsigned long long u64;
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
typedef __int64 i64;
typedef unsigned __int64 u64;
#else
typedef long i64;
typedef unsigned long u64;
#endif

#define WIN32_TYPES_STATIC_ASSERT(c, m) typedef s8 win32_vast_api_types_assert_##m[(c) ? 1 : -1]
WIN32_TYPES_STATIC_ASSERT(sizeof(u64) == 8, u64_size_must_be_8);
WIN32_TYPES_STATIC_ASSERT(sizeof(i64) == 8, i64_size_must_be_8);
#undef WIN32_TYPES_STATIC_ASSERT

/* #############################################################################
 * # [SECTION] Win32 "windows.h" substitution for fast compilation
 * #############################################################################
 */
#define WIN32_API(r) __declspec(dllimport) r __stdcall

/* clang-format off */
#define INVALID_HANDLE            ((void *)-1)
#define GENERIC_READ              0x80000000L
#define GENERIC_WRITE             0x40000000L
#define CREATE_ALWAYS             2
#define FILE_SHARE_READ           0x00000001
#define FILE_SHARE_WRITE          0x00000002
#define FILE_SHARE_DELETE         0x00000004
#define OPEN_EXISTING             3
#define FILE_ATTRIBUTE_NORMAL     0x00000080
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000
#define MEM_COMMIT                0x00001000
#define MEM_RESERVE               0x00002000
#define PAGE_READWRITE            0x04
#define WA_INACTIVE               0
#define LOWORD(l)                 ((u16)(((u64)(l)) & 0xffff))
#define WM_ACTIVATE               0x0006
#define WM_ACTIVATEAPP            0x001C
#define WM_EXITSIZEMOVE           0x0232
#define WM_ENTERSIZEMOVE          0x0231
#define WM_ERASEBKGND             0x0014
#define WM_CREATE                 0x0001
#define WM_CLOSE                  0x0010
#define WM_QUIT                   0x0012
#define WM_SIZE                   0x0005
#define WM_INPUT                  0x00FF
#define WM_MOUSEMOVE              0x0200
#define WM_MOUSEWHEEL             0x020A
#define WM_CAPTURECHANGED         0x0215
#define WM_DEVICECHANGE           0x0219
#define WM_LBUTTONDOWN            0x0201
#define WM_LBUTTONUP              0x0202
#define WM_MBUTTONDOWN            0x0207
#define WM_MBUTTONUP              0x0208
#define WM_RBUTTONDOWN            0x0204
#define WM_RBUTTONUP              0x0205
#define WM_SYSCOMMAND             0x0112
#define SC_KEYMENU                0xF100
#define DBT_DEVICEARRIVAL         0x8000
#define DBT_DEVICEREMOVECOMPLETE  0x8004
#define DBT_DEVNODES_CHANGED      0x0007
#define SIZE_MINIMIZED            1
#define CS_OWNDC                  0x0020
#define HWND_TOPMOST              ((void *)-1)
#define HWND_TOP                  ((void *)0)
#define WS_CLIPSIBLINGS           0x04000000
#define WS_CLIPCHILDREN           0x02000000
#define WS_THICKFRAME             0x00040000L
#define WS_MINIMIZEBOX            0x00020000L
#define WS_MAXIMIZEBOX            0x00010000L
#define WS_CAPTION                0x00C00000L
#define WS_SYSMENU                0x00080000L
#define WS_OVERLAPPED             0x00000000L
#define WS_OVERLAPPEDWINDOW       (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)
#define SWP_NOSIZE                0x0001
#define SWP_NOMOVE                0x0002
#define SWP_NOZORDER              0x0004
#define SWP_SHOWWINDOW            0x0040
#define SWP_NOOWNERZORDER         0x0200
#define SWP_FRAMECHANGED          0x0020
#define SW_SHOW                   5
#define GWL_STYLE                 -16
#define GWLP_USERDATA             -21
#define MONITOR_DEFAULTTONEAREST  0x00000002
#define PM_REMOVE                 0x0001
#define PFD_DOUBLEBUFFER          0x00000001
#define PFD_SUPPORT_OPENGL        0x00000020
#define PFD_DRAW_TO_WINDOW        0x00000004
#define PFD_TYPE_RGBA             0
#define MAKEINTRESOURCEA(i)       ((s8 *)((u32)((u16)(i))))
#define IDC_ARROW                 MAKEINTRESOURCEA(32512)
#define RIDEV_INPUTSINK           0x00000100
#define RID_INPUT                 0x10000003
#define RIM_TYPEMOUSE             0
#define RIM_TYPEKEYBOARD          1
#define RI_KEY_BREAK              1
#define MOUSE_MOVE_ABSOLUTE       0x01
#define WHEEL_DELTA               120
#define HIGH_PRIORITY_CLASS       0x80
#define THREAD_PRIORITY_HIGHEST   2
#define ES_SYSTEM_REQUIRED        ((u32)0x00000001)
#define ES_DISPLAY_REQUIRED       ((u32)0x00000002)
#define ES_CONTINUOUS             ((u32)0x80000000)
#define TH32CS_SNAPTHREAD         0x00000004
/* clang-format on */

typedef i64 (*WNDPROC)(void *, u32, u64, i64);

typedef struct CREATESTRUCTA
{
  void *lpCreateParams;
  void *hInstance;
  void *hMenu;
  void *hwndParent;
  i32 cy;
  i32 cx;
  i32 y;
  i32 x;
  i32 style;
  s8 *lpszName;
  s8 *lpszClass;
  u32 dwExStyle;

} CREATESTRUCTA;

typedef struct WNDCLASSA
{
  u32 style;
  WNDPROC lpfnWndProc;
  i32 cbClsExtra;
  i32 cbWndExtra;
  void *hInstance;
  void *hIcon;
  void *hCursor;
  void *hbrBackground;
  s8 *lpszMenuName;
  s8 *lpszClassName;

} WNDCLASSA;

typedef struct POINT
{
  i32 x;
  i32 y;

} POINT;

typedef struct RECT
{
  i32 left;
  i32 top;
  i32 right;
  i32 bottom;

} RECT;

typedef struct MSG
{
  void *hwnd;
  u32 message;
  u64 wParam;
  i64 lParam;
  u32 time;
  POINT pt;
  u32 lPrivate;

} MSG;

typedef struct PIXELFORMATDESCRIPTOR
{
  u16 nSize;
  u16 nVersion;
  u32 dwFlags;
  u8 iPixelType;
  u8 cColorBits;
  u8 cRedBits;
  u8 cRedShift;
  u8 cGreenBits;
  u8 cGreenShift;
  u8 cBlueBits;
  u8 cBlueShift;
  u8 cAlphaBits;
  u8 cAlphaShift;
  u8 cAccumBits;
  u8 cAccumRedBits;
  u8 cAccumGreenBits;
  u8 cAccumBlueBits;
  u8 cAccumAlphaBits;
  u8 cDepthBits;
  u8 cStencilBits;
  u8 cAuxBuffers;
  u8 iLayerType;
  u8 bReserved;
  u32 dwLayerMask;
  u32 dwVisibleMask;
  u32 dwDamageMask;

} PIXELFORMATDESCRIPTOR;

typedef struct FILETIME
{
  u32 dwLowDateTime;
  u32 dwHighDateTime;

} FILETIME;

typedef union _ULARGE_INTEGER
{
  struct
  {
    u32 LowPart;
    u32 HighPart;

  } u;

  u64 QuadPart;

} ULARGE_INTEGER;

typedef struct WIN32_FILE_ATTRIBUTE_DATA
{
  u32 dwFileAttributes;
  FILETIME ftCreationTime;
  FILETIME ftLastAccessTime;
  FILETIME ftLastWriteTime;
  u32 nFileSizeHigh;
  u32 nFileSizeLow;

} WIN32_FILE_ATTRIBUTE_DATA;

typedef struct RAWINPUTDEVICE
{
  u16 usUsagePage;
  u16 usUsage;
  u32 dwFlags;
  void *hwndTarget;

} RAWINPUTDEVICE;

typedef struct RAWINPUTHEADER
{
  u32 dwType;
  u32 dwSize;
  void *hDevice;
  u64 wParam;

} RAWINPUTHEADER;

typedef struct RAWKEYBOARD
{
  u16 MakeCode;
  u16 Flags;
  u16 Reserved;
  u16 VKey;
  u32 Message;
  u32 ExtraInformation;

} RAWKEYBOARD;

typedef struct RAWMOUSE
{
  u16 usFlags;
  u16 usButtonFlags;
  u16 usButtonData;
  u32 ulRawButtons;
  i32 lLastX;
  i32 lLastY;
  u32 ulExtraInformation;

} RAWMOUSE;

typedef struct RAWHID
{
  u32 dwSizeHid;
  u32 dwCount;
  u8 bRawData[1];

} RAWHID;

typedef struct RAWINPUT
{
  RAWINPUTHEADER header;

  union
  {
    RAWMOUSE mouse;
    RAWKEYBOARD keyboard;
    RAWHID hid;

  } data;

} RAWINPUT;

typedef struct PROCESS_MEMORY_COUNTERS_EX
{
  u32 cb;
  u32 PageFaultCount;
  u64 PeakWorkingSetSize;
  u64 WorkingSetSize;
  u64 QuotaPeakPagedPoolUsage;
  u64 QuotaPagedPoolUsage;
  u64 QuotaPeakNonPagedPoolUsage;
  u64 QuotaNonPagedPoolUsage;
  u64 PagefileUsage;
  u64 PeakPagefileUsage;
  u64 PrivateUsage;

} PROCESS_MEMORY_COUNTERS_EX;

typedef struct THREADENTRY32
{
  u32 dwSize;
  u32 cntUsage;
  u32 th32ThreadID;
  u32 th32OwnerProcessID;
  i32 tpBasePri;
  i32 tpDeltaPri;
  u32 dwFlags;

} THREADENTRY32;

typedef struct WINDOWPLACEMENT
{
  u32 length;
  u32 flags;
  u32 showCmd;
  POINT ptMinPosition;
  POINT ptMaxPosition;
  RECT rcNormalPosition;
  RECT rcDevice;

} WINDOWPLACEMENT;

typedef struct MONITORINFO
{
  u32 cbSize;
  RECT rcMonitor;
  RECT rcWork;
  u32 dwFlags;

} MONITORINFO;

/* clang-format off */
WIN32_API(void *) GetStdHandle(u32 nStdHandle);
WIN32_API(i32)    CloseHandle(void *hObject);
WIN32_API(void *) LoadLibraryA(s8 *lpLibFileName);
WIN32_API(i32)    FreeLibrary(void *hLibModule);
WIN32_API(void *) GetProcAddress(void *hModule, char *lpProcName);
WIN32_API(i32)    SetProcessDPIAware(void);
WIN32_API(void *) VirtualAlloc(void *lpAddress, u32 dwSize, u32 flAllocationType, u32 flProtect);
WIN32_API(i32)    VirtualFree(void *lpAddress, u32 dwSize, u32 dwFreeType);
WIN32_API(void *) CreateFileA(s8 *lpFileName, u32 dwDesiredAccess, u32 dwShareMode, void *, u32 dwCreationDisposition, u32 dwFlagsAndAttributes, void *hTemplateFile);
WIN32_API(u32)    GetFileSize(void *hFile, u32 *lpFileSizeHigh);
WIN32_API(i32)    ReadFile(void *hFile, void *lpBuffer, u32 nNumberOfBytesToRead, u32 *lpNumberOfBytesRead, void *lpOverlapped);
WIN32_API(i32)    WriteFile(void *hFile, void *lpBuffer, u32 nNumberOfBytesToWrite, u32 *lpNumberOfBytesWritten, void *lpOverlapped);
WIN32_API(i32)    CopyFileA(s8 *lpExistingFileName, s8 *lpNewFileName, i32 bFailIfExists);
WIN32_API(i32)    CompareFileTime(FILETIME *lpFileTime1, FILETIME *lpFileTime2);
WIN32_API(i32)    GetFileAttributesExA(s8 *lpFileName, u32 fInfoLevelId, void *lpFileInformation);
WIN32_API(void)   Sleep(u32 dwMilliseconds);
WIN32_API(void)   ExitProcess(u32 uExitCode);
WIN32_API(i32)    PeekMessageA(MSG* lpMsg, void *hWnd, u32 wMsgFilterMin, u32 wMsgFilterMax, u32 wRemoveMsg);
WIN32_API(i32)    GetMessageA(MSG* lpMsg, void *hWnd, u32 wMsgFilterMin, u32 wMsgFilterMax);
WIN32_API(i64)    DispatchMessageA(MSG *lpMsg);
WIN32_API(i64)    DefWindowProcA(void *hWnd, u32 Msg, u64 wParam, i64 lParam);
WIN32_API(i64)    SetWindowLongPtrA(void *hWnd, i32 nIndex, i64 dwNewLong);
WIN32_API(i64)    GetWindowLongPtrA(void *hWnd, i32 nIndex);
WIN32_API(void *) GetModuleHandleA(s8 *lpModuleName);
WIN32_API(void *) LoadCursorA(void *hInstance, s8 *lpCursorName);
WIN32_API(void *) LoadIconA(void *hInstance, s8 *lpIconName);
WIN32_API(u16)    RegisterClassA(WNDCLASSA *lpWndClass);
WIN32_API(void *) CreateWindowExA(u32 dwExStyle, s8 *lpClassName, s8 *lpWindowName, u32 dwStyle, i32 X, i32 Y, i32 nWidth, i32 nHeight, void *hWndParent, void *hMenu, void *hInstance, void *lpParam);
WIN32_API(void *) GetDC(void *hWnd);
WIN32_API(i32)    ReleaseDC(void *hWnd, void *hDC);
WIN32_API(i32)    SwapBuffers(void *unnamedParam1);
WIN32_API(i32)    ChoosePixelFormat(void *hdc, PIXELFORMATDESCRIPTOR *ppfd);
WIN32_API(i32)    SetPixelFormat(void *hdc, i32 format, PIXELFORMATDESCRIPTOR *ppfd);
WIN32_API(i32)    DescribePixelFormat(void *hdc, i32 iPixelFormat, u32 nBytes, PIXELFORMATDESCRIPTOR* ppfd);
WIN32_API(i32)    ShowWindow(void *hWnd, i32 nCmdShow);
WIN32_API(i32)    DestroyWindow(void *hWnd);
WIN32_API(i32)    AdjustWindowRect(RECT* lpRect, u32 dwStyle, i32 bMenu);
WIN32_API(i32)    QueryPerformanceCounter(i64 *lpPerformanceCount);
WIN32_API(i32)    QueryPerformanceFrequency(i64 *lpFrequency);
WIN32_API(s8 *)   GetCommandLineA(void);
WIN32_API(i32)    RegisterRawInputDevices(RAWINPUTDEVICE* pRawInputDevices, u32 uiNumDevices, u32 cbSize);
WIN32_API(u32)    GetRawInputData(void *hRawInput, u32 uiCommand, void *pData, u32 *pcbSize, u32 cbSizeHeader);
WIN32_API(i32)    GetCursorPos(POINT *lpPoint);
WIN32_API(i32)    ClipCursor(RECT *lpRect);
WIN32_API(i32)    ShowCursor(i32 bShow);
WIN32_API(i32)    SetCursorPos(i32 X, i32 Y);
WIN32_API(void *) SetCapture(void *hWnd);
WIN32_API(i32)    ReleaseCapture(void);
WIN32_API(i32)    ScreenToClient(void *hWnd, POINT *lpPoint);
WIN32_API(i32)    ClientToScreen(void *hWnd, POINT *lpPoint);
WIN32_API(i32)    MessageBoxA(void* hWnd, s8* lpText, s8* lpCaption, u32 uType);

WIN32_API(i32)    GetWindowLongA(void *hWnd, i32 nIndex);
WIN32_API(i32)    GetWindowPlacement(void *hWnd, WINDOWPLACEMENT *lpwndpl);
WIN32_API(i32)    GetMonitorInfoA(void *hMonitor, MONITORINFO* lpmi);
WIN32_API(void *) MonitorFromWindow(void *hwnd, u32 dwFlags);
WIN32_API(i32)    SetWindowLongA(void *hWnd, i32 nIndex, i32 dwNewLong);
WIN32_API(i32)    SetWindowPos(void *hWnd, void *hWndInsertAfter, i32 X, i32 Y, i32 cx, i32 cy, u32 uFlags);
WIN32_API(i32)    SetWindowPlacement(void *hWnd, WINDOWPLACEMENT *lpwndpl);
WIN32_API(i32)    GetClientRect(void *hWnd, RECT* lpRect);
WIN32_API(u8)     SetWindowTextA(void *hWnd, s8* lpString);

WIN32_API(void *) GetCurrentProcess(void);
WIN32_API(u32)    GetCurrentProcessId(void);
WIN32_API(i32)    SetPriorityClass(void *hProcess, u32 dwPriorityClass);
WIN32_API(void *) GetCurrentThread(void);
WIN32_API(i32)    SetThreadPriority(void *hThread, i32 nPriority);
WIN32_API(u32)    SetThreadExecutionState(u32 esFlags);
WIN32_API(i32)    GetProcessHandleCount(void* hProcess, u32* pdwHandleCount);
WIN32_API(void *) CreateToolhelp32Snapshot(u32 dwFlags, u32 th32ProcessID);
WIN32_API(i32)    Thread32First(void* hSnapshot, THREADENTRY32* lpte);
WIN32_API(i32)    Thread32Next(void* hSnapshot, THREADENTRY32* lpte);
/* clang-format on */

/* #############################################################################
 * # [SECTION] XInput gamepad controller support
 * #############################################################################
 */
/* clang-format off */
#define XINPUT_USER_MAX_COUNT               4
#define XINPUT_GAMEPAD_DPAD_UP              0x0001
#define XINPUT_GAMEPAD_DPAD_DOWN            0x0002
#define XINPUT_GAMEPAD_DPAD_LEFT            0x0004
#define XINPUT_GAMEPAD_DPAD_RIGHT           0x0008
#define XINPUT_GAMEPAD_START                0x0010
#define XINPUT_GAMEPAD_BACK                 0x0020
#define XINPUT_GAMEPAD_LEFT_THUMB           0x0040
#define XINPUT_GAMEPAD_RIGHT_THUMB          0x0080
#define XINPUT_GAMEPAD_LEFT_SHOULDER        0x0100
#define XINPUT_GAMEPAD_RIGHT_SHOULDER       0x0200
#define XINPUT_GAMEPAD_A                    0x1000
#define XINPUT_GAMEPAD_B                    0x2000
#define XINPUT_GAMEPAD_X                    0x4000
#define XINPUT_GAMEPAD_Y                    0x8000
#define XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE  7849
#define XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE 8689
#define XINPUT_GAMEPAD_TRIGGER_THRESHOLD    30
/* clang-format on */

typedef struct XINPUT_GAMEPAD
{
  u16 wButtons;
  u8 bLeftTrigger;
  u8 bRightTrigger;
  i16 sThumbLX;
  i16 sThumbLY;
  i16 sThumbRX;
  i16 sThumbRY;

} XINPUT_GAMEPAD;

typedef struct XINPUT_STATE
{
  u32 dwPacketNumber;
  XINPUT_GAMEPAD Gamepad;

} XINPUT_STATE;

typedef u32(__stdcall *XInputGetStateFunc)(u32 dwUserIndex, XINPUT_STATE *pState);

static XInputGetStateFunc XInputGetState = 0;

VAST_API u8 win32_xinput_load(void)
{
  void *xinput_lib = LoadLibraryA("xinput1_4.dll");

  if (!xinput_lib)
  {
    xinput_lib = LoadLibraryA("xinput1_3.dll");
  }

  if (!xinput_lib)
  {
    xinput_lib = LoadLibraryA("xinput9_1_0.dll");
  }

  if (!xinput_lib)
  {
    return 0;
  }

  *(void **)(&XInputGetState) = GetProcAddress(xinput_lib, "XInputGetState");

  if (!XInputGetState)
  {
    FreeLibrary(xinput_lib);
    return 0;
  }

  return 1;
}

VAST_API f32 win32_xinput_process_thumbstick(i16 value, i16 deadzone)
{
  f32 result = 0.0f;

  if (value > deadzone)
  {
    result = (f32)(value - deadzone) / (32767.0f - deadzone);
  }
  else if (value < -deadzone)
  {
    result = (f32)(value + deadzone) / (32768.0f - deadzone);
  }

  return result;
}

VAST_API VAST_INLINE f32 win32_xinput_process_trigger(u8 value)
{
  return value > XINPUT_GAMEPAD_TRIGGER_THRESHOLD ? (f32)value / 255.0f : 0.0f;
}

/* #############################################################################
 * # [SECTION] Direct Sound Declarations
 * #############################################################################
 */
/* clang-format off */
#define DSERR_BUFFERLOST            0x88780096L
#define DS_FAILED(hr)               (((i32)(hr)) < 0)
#define DS_SUCCEEDED(hr)            (((i32)(hr)) >= 0)
#define WAVE_FORMAT_PCM             1
#define DSSCL_PRIORITY              2
#define DSBCAPS_PRIMARYBUFFER       0x00000001u
#define DSBCAPS_GLOBALFOCUS         0x00008000u
#define DSBCAPS_GETCURRENTPOSITION2 0x00010000u
#define DSBPLAY_LOOPING             0x00000001u
/* clang-format on */

typedef struct GUID
{
  u32 Data1;
  u16 Data2;
  u16 Data3;
  u8 Data4[8];

} GUID;

typedef struct WAVEFORMATEX
{
  u16 wFormatTag;
  u16 nChannels;
  u32 nSamplesPerSec;
  u32 nAvgBytesPerSec;
  u16 nBlockAlign;
  u16 wBitsPerSample;
  u16 cbSize;

} WAVEFORMATEX;

typedef struct DSBUFFERDESC
{
  u32 dwSize;
  u32 dwFlags;
  u32 dwBufferBytes;
  u32 dwReserved;
  WAVEFORMATEX *lpwfxFormat;
  GUID guid3DAlgorithm;

} DSBUFFERDESC;

typedef struct IDirectSound IDirectSound;
typedef struct IDirectSoundBuffer IDirectSoundBuffer;

typedef struct IDirectSoundBufferVtbl
{
  /* IUnknown */
  i32 (*QueryInterface)(IDirectSoundBuffer *This, GUID *riid, void **ppvObj);
  u32 (*AddRef)(IDirectSoundBuffer *This);
  u32 (*Release)(IDirectSoundBuffer *This);

  /* IDirectSoundBuffer */
  i32 (*GetCaps)(IDirectSoundBuffer *This, void *pDSBufferCaps);
  i32 (*GetCurrentPosition)(IDirectSoundBuffer *This, u32 *pdwCurrentPlayCursor, u32 *pdwCurrentWriteCursor);
  i32 (*GetFormat)(IDirectSoundBuffer *This, WAVEFORMATEX *pwfxFormat, u32 dwSizeAllocated, u32 *pdwSizeWritten);
  i32 (*GetVolume)(IDirectSoundBuffer *This, i32 *plVolume);
  i32 (*GetPan)(IDirectSoundBuffer *This, i32 *plPan);
  i32 (*GetFrequency)(IDirectSoundBuffer *This, u32 *pdwFrequency);
  i32 (*GetStatus)(IDirectSoundBuffer *This, u32 *pdwStatus);
  i32 (*Initialize)(IDirectSoundBuffer *This, IDirectSound *pDirectSound, DSBUFFERDESC *pcDSBufferDesc);
  i32 (*Lock)(IDirectSoundBuffer *This, u32 dwOffset, u32 dwBytes, void **ppvAudioPtr1, u32 *pdwAudioBytes1, void **ppvAudioPtr2, u32 *pdwAudioBytes2, u32 dwFlags);
  i32 (*Play)(IDirectSoundBuffer *This, u32 dwReserved1, u32 dwPriority, u32 dwFlags);
  i32 (*SetCurrentPosition)(IDirectSoundBuffer *This, u32 dwNewPosition);
  i32 (*SetFormat)(IDirectSoundBuffer *This, WAVEFORMATEX *pcfxFormat);
  i32 (*SetVolume)(IDirectSoundBuffer *This, i32 lVolume);
  i32 (*SetPan)(IDirectSoundBuffer *This, i32 lPan);
  i32 (*SetFrequency)(IDirectSoundBuffer *This, u32 dwFrequency);
  i32 (*Stop)(IDirectSoundBuffer *This);
  i32 (*Unlock)(IDirectSoundBuffer *This, void *pvAudioPtr1, u32 dwAudioBytes1, void *pvAudioPtr2, u32 dwAudioBytes2);
  i32 (*Restore)(IDirectSoundBuffer *This);

} IDirectSoundBufferVtbl;

struct IDirectSoundBuffer
{
  IDirectSoundBufferVtbl *lpVtbl;
};

typedef struct IDirectSoundVtbl
{
  /* IUnknown */
  i32 (*QueryInterface)(IDirectSound *This, GUID *riid, void **ppvObj);
  u32 (*AddRef)(IDirectSound *This);
  u32 (*Release)(IDirectSound *This);

  /* IDirectSound */
  i32 (*CreateSoundBuffer)(IDirectSound *This, DSBUFFERDESC *pcDSBufferDesc, IDirectSoundBuffer **ppDSBuffer, void *pUnkOuter);
  i32 (*GetCaps)(IDirectSound *This, void *pDSCaps);
  i32 (*DuplicateSoundBuffer)(IDirectSound *This, IDirectSoundBuffer *pDSBufferOriginal, IDirectSoundBuffer **ppDSBufferDuplicate);
  i32 (*SetCooperativeLevel)(IDirectSound *This, void *hwnd, u32 dwLevel);
  i32 (*Compact)(IDirectSound *This);
  i32 (*GetSpeakerConfig)(IDirectSound *This, u32 *pdwSpeakerConfig);
  i32 (*SetSpeakerConfig)(IDirectSound *This, u32 dwSpeakerConfig);
  i32 (*Initialize)(IDirectSound *This, GUID *pcGuidDevice);

} IDirectSoundVtbl;

struct IDirectSound
{
  IDirectSoundVtbl *lpVtbl;
};

/* #############################################################################
 * # [SECTION] Direct Sound Loader
 * #############################################################################
 */
typedef i32 (*direct_sound_create)(GUID *pcGuidDevice, IDirectSound **ppDS, void *pUnkOuter);

static direct_sound_create DirectSoundCreate = 0;

VAST_API u8 win32_direct_sound_load(void)
{
  void *dsound_lib = LoadLibraryA("dsound.dll");

  if (!dsound_lib)
  {
    return 0;
  }

  *(void **)(&DirectSoundCreate) = GetProcAddress(dsound_lib, "DirectSoundCreate");

  if (!DirectSoundCreate)
  {
    return 0;
  }

  return 1;
}

/* #############################################################################
 * # [SECTION] Win32 WGL functions
 * #############################################################################
 */
/* clang-format off */
#define WGL_DRAW_TO_WINDOW_ARB                 0x2001
#define WGL_SUPPORT_OPENGL_ARB                 0x2010
#define WGL_DOUBLE_BUFFER_ARB                  0x2011
#define WGL_PIXEL_TYPE_ARB                     0x2013
#define WGL_TYPE_RGBA_ARB                      0x202B
#define WGL_ACCELERATION_ARB                   0x2003
#define WGL_FULL_ACCELERATION_ARB              0x2027
#define WGL_COLOR_BITS_ARB                     0x2014
#define WGL_ALPHA_BITS_ARB                     0x201B
#define WGL_DEPTH_BITS_ARB                     0x2022
#define WGL_STENCIL_BITS_ARB                   0x2023
#define WGL_CONTEXT_MAJOR_VERSION_ARB          0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB          0x2092
#define WGL_CONTEXT_PROFILE_MASK_ARB           0x9126
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB       0x00000001
#define WGL_CONTEXT_FLAGS_ARB                  0x2094
#define WGL_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB 0x00000002
/* clang-format on */

typedef void *(*PROC)(void);

typedef PROC(__stdcall *PFNWGLGETPROCADDRESSPROC)(char *);
static PFNWGLGETPROCADDRESSPROC wglGetProcAddress;

typedef void *(*PFNWGLCREATECONTEXTPROC)(void *unnamedParam1);
static PFNWGLCREATECONTEXTPROC wglCreateContext;

typedef i32 (*PFNWGLDELETECONTEXTPROC)(void *unnamedParam1);
static PFNWGLDELETECONTEXTPROC wglDeleteContext;

typedef i32 (*PFNWGLMAKECURRENTPROC)(void *unnamedParam1, void *unnamedParam2);
static PFNWGLMAKECURRENTPROC wglMakeCurrent;

typedef i32 (*PFNWGLCHOOSEPIXELFORMATARBPROC)(void *hdc, i32 *piAttribIList, f32 *pfAttribFList, u32 nMaxFormats, i32 *piFormats, u32 *nNumFormats);
static PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;

typedef void *(*PFNWGLCREATECONTEXTATTRIBSARBPROC)(void *hDC, void *hShareContext, i32 *attribList);
static PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;

typedef u8 (*PFNWGLSWAPINTERVALEXTPROC)(i32 interval);
static PFNWGLSWAPINTERVALEXTPROC wglSwapIntervalEXT;

typedef i32 (*PFNWGLGETSWAPINTERVALEXTPROC)(void);
static PFNWGLGETSWAPINTERVALEXTPROC wglGetSwapIntervalEXT;

/* #############################################################################
 * # [SECTION] WIN32 OpenGL Function Loader
 * #############################################################################
 */
typedef PROC (*win32_vast_opengl_function_loader)(s8 *function_name);

VAST_API VAST_INLINE u8 win32_wgl_load_functions_core(win32_vast_opengl_function_loader load)
{
  if (!load)
  {
    return 0;
  }

#ifdef _MSC_VER
#pragma warning(disable : 4068)
#endif
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"

  wglCreateContext = (PFNWGLCREATECONTEXTPROC)load("wglCreateContext");
  wglDeleteContext = (PFNWGLDELETECONTEXTPROC)load("wglDeleteContext");
  wglMakeCurrent = (PFNWGLMAKECURRENTPROC)load("wglMakeCurrent");

#pragma GCC diagnostic pop

  return 1;
}

VAST_API VAST_INLINE u8 win32_wgl_load_functions_context(win32_vast_opengl_function_loader load)
{
  if (!load)
  {
    return 0;
  }

#ifdef _MSC_VER
#pragma warning(disable : 4068)
#endif
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"

  wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)load("wglChoosePixelFormatARB");
  wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)load("wglCreateContextAttribsARB");
  wglSwapIntervalEXT = (PFNWGLSWAPINTERVALEXTPROC)load("wglSwapIntervalEXT");
  wglGetSwapIntervalEXT = (PFNWGLGETSWAPINTERVALEXTPROC)load("wglGetSwapIntervalEXT");

#pragma GCC diagnostic pop

  return 1;
}

/* #############################################################################
 * # [SECTION] Structs and Data
 * #############################################################################
 */
typedef struct win32_vast_application
{
  void *hDLL;
  FILETIME lastWriteTime;
  s8 *dllName;
} win32_vast_application;

typedef struct win32_sound_output
{
  i32 SamplesPerSecond;
  u32 RunningSampleIndex;
  i32 BytesPerSample;
  u32 SecondaryBufferSize;
  u32 SafetyBytes;

} win32_sound_output;

typedef struct win32_vast_state
{
  win32_vast_application application;

  vast_platform_state platform_state;
  vast_platform_memory platform_memory;

  u32 window_width_pending;
  u32 window_height_pending;

  u8 controller_id;           /* The XInput id associated with this controller */
  u8 controller_check_needed; /* If a device is plugged in or disconnected we should check XInput controller state again */

  /* Win32 specific information */
  void *window_handle;
  void *device_context;
  WINDOWPLACEMENT g_wpPrev;
  i32 thread_count;

  /* DirectSound specific */
  IDirectSoundBuffer *GlobalSecondaryBuffer;
  win32_sound_output sound_output;
  u8 SoundIsValid;
  u32 PlayCursor;
  u32 WriteCursor;
  u32 ByteToLock;
  u32 BytesToWrite;

} win32_vast_state;

typedef struct win32_process_memory_info
{
  u64 private_bytes; /* Commit charge (what you asked for) */
  u64 working_set;   /* RAM currently used */
  u64 peak_working_set;
} win32_process_memory_info;

/* #############################################################################
 * # [SECTION] WIN32 specifiy functions
 * #############################################################################
 */
VAST_API u8 win32_print(s8 *str)
{
  static u32 written;
  static void *log_file;

  if (!log_file)
  {
    log_file = CreateFileA("vast.log", GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
  }

  {
    s8 *p = str;
    u32 len = 0;

    while (*p++)
    {
      len++;
    }

    WriteFile(log_file, str, len, &written, 0);
  }

  return 1;
}

VAST_API u8 win32_file_size(s8 *filename, u32 *file_size)
{
  WIN32_FILE_ATTRIBUTE_DATA fad;

  if (!GetFileAttributesExA(filename, 0, &fad))
  {
    return 0;
  }

  /* Only support up to 4GB files */
  if (fad.nFileSizeHigh != 0)
  {
    return 0;
  }

  *file_size = fad.nFileSizeLow;

  return 1;
}

VAST_API u8 win32_file_mod_signature(s8 *filename, u32 *file_mod_signature)
{
  WIN32_FILE_ATTRIBUTE_DATA fad;
  ULARGE_INTEGER uli;

  if (!GetFileAttributesExA(filename, 0, &fad))
  {
    return 0;
  }

  uli.u.LowPart = fad.ftLastWriteTime.dwLowDateTime;
  uli.u.HighPart = fad.ftLastWriteTime.dwHighDateTime;

  /* fold quad part (64 bit) to 32 bit */
  *file_mod_signature = (u32)(uli.QuadPart ^ (uli.QuadPart >> 32)) ^ fad.nFileSizeLow;

  return 1;
}

VAST_API u8 win32_file_read(s8 *filename, u8 *buffer, u32 buffer_size)
{
  void *hFile = INVALID_HANDLE;
  u32 bytesRead = 0;
  i32 attempt;

  /* Retry loop for hot-reload: file might be locked or partially written */
  for (attempt = 0; attempt < 4; ++attempt)
  {
    hFile = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);

    if (hFile != INVALID_HANDLE)
    {
      break;
    }

    Sleep(5); /* Small delay */
  }

  if (hFile == INVALID_HANDLE)
  {
    return 0;
  }

  if (!ReadFile(hFile, buffer, buffer_size, &bytesRead, 0) || bytesRead != buffer_size)
  {
    CloseHandle(hFile);
    return 0;
  }

  CloseHandle(hFile);
  return 1;
}

VAST_API u8 win32_file_write(s8 *filename, u8 *buffer, u32 buffer_size)
{
  void *hFile = INVALID_HANDLE;
  u32 totalWritten = 0;
  i32 attempt;

  if (!filename || (!buffer && buffer_size > 0))
  {
    return 0;
  }

  for (attempt = 0; attempt < 4; ++attempt)
  {
    hFile = CreateFileA(filename, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

    if (hFile != INVALID_HANDLE)
    {
      break;
    }

    Sleep(5);
  }

  if (hFile == INVALID_HANDLE)
  {
    return 0;
  }

  while (totalWritten < buffer_size)
  {
    u32 bytesWritten = 0;

    if (!WriteFile(hFile, buffer + totalWritten, buffer_size - totalWritten, &bytesWritten, 0) || bytesWritten == 0)
    {
      CloseHandle(hFile);
      return 0;
    }

    totalWritten += bytesWritten;
  }

  CloseHandle(hFile);

  return 1;
}

VAST_API VAST_INLINE FILETIME win32_file_mod_time(s8 *file)
{
  static FILETIME empty = {0, 0};
  WIN32_FILE_ATTRIBUTE_DATA fad;
  return GetFileAttributesExA(file, 0, &fad) ? fad.ftLastWriteTime : empty;
}

VAST_API f64 win32_time_ms_current(void)
{
  static i64 freq;

  i64 time;

  if (!freq)
  {
    QueryPerformanceFrequency(&freq);
  }

  if (!QueryPerformanceCounter(&time))
  {
    return 0.0;
  }

  return ((f64)time * 1000.0) / (f64)freq;
}

VAST_API VAST_INLINE u8 win32_enable_high_priority(void)
{
  if (!SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS))
  {
    return 0;
  }

  if (!SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST))
  {
    return 0;
  }

  if (!SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED))
  {
    return 0;
  }

  return 1;
}

VAST_API VAST_INLINE u8 win32_enable_dpi_awareness(void)
{
  /* Try Windows 10 / 11 (Per-Monitor V2) */
  void *user32 = GetModuleHandleA("user32.dll");

  void *shcore;

  if (user32)
  {
    typedef i32(__stdcall * SetProcessDpiAwarenessContextProc)(void *);
    SetProcessDpiAwarenessContextProc setProcessDpiAwarenessContext;

    *(void **)(&setProcessDpiAwarenessContext) = GetProcAddress(user32, "SetProcessDpiAwarenessContext");

    if (setProcessDpiAwarenessContext && setProcessDpiAwarenessContext((void *)-4)) /* DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2  */
    {
      return 1;
    }
  }

  shcore = LoadLibraryA("Shcore.dll");

  if (shcore)
  {
    typedef i32(__stdcall * SetProcessDpiAwarenessProc)(i32);
    SetProcessDpiAwarenessProc setDpiAwareness;

    *(void **)(&setDpiAwareness) = GetProcAddress(shcore, "SetProcessDpiAwareness");

    if (setDpiAwareness)
    {
      setDpiAwareness(2); /* PROCESS_PER_MONITOR_DPI_AWARE */
    }

    FreeLibrary(shcore);
  }
  else
  {
    SetProcessDPIAware();
  }

  return 1;
}

VAST_API VAST_INLINE u8 win32_enable_high_resolution_timer(void)
{
  void *winmm = LoadLibraryA("Winmm.dll");

  if (winmm)
  {
    typedef u32(__stdcall * timeBeginPeriodProc)(u32);
    timeBeginPeriodProc timeBeginPeriod;

    u32 res = 0;

    *(void **)(&timeBeginPeriod) = GetProcAddress(winmm, "timeBeginPeriod");

    if (!timeBeginPeriod)
    {
      return 0;
    }

    res = timeBeginPeriod(1);

    /* TIMERR_NOCANDO */
    if (res == 97)
    {
      return 0;
    }
  }

  return 1;
}

VAST_API i32 win32_process_thread_count(void)
{
  u32 pid = GetCurrentProcessId();
  void *snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  THREADENTRY32 te;
  i32 count = 0;

  if (snapshot == INVALID_HANDLE)
  {
    return 0;
  }

  te.dwSize = sizeof(te);

  if (Thread32First(snapshot, &te))
  {
    do
    {
      if (te.th32OwnerProcessID == pid)
      {
        count++;
      }
    } while (Thread32Next(snapshot, &te));
  }

  CloseHandle(snapshot);

  return count;
}

u8 win32_process_memory(win32_process_memory_info *out)
{
  typedef i32(__stdcall * GetProcessMemoryInfo_Fn)(void *, PROCESS_MEMORY_COUNTERS_EX *, u32);
  static GetProcessMemoryInfo_Fn pGetMemInfo = 0;
  static i32 initialized = 0;

  PROCESS_MEMORY_COUNTERS_EX pmc;

  if (!initialized)
  {
    /* Win7+ */
    void *kernel32 = LoadLibraryA("kernel32.dll");

    if (kernel32)
    {
      *(void **)(&pGetMemInfo) = GetProcAddress(kernel32, "K32GetProcessMemoryInfo");
    }

    /* Vista and older */
    if (!pGetMemInfo)
    {
      void *psapi = LoadLibraryA("psapi.dll");

      if (psapi)
      {
        *(void **)(&pGetMemInfo) = GetProcAddress(psapi, "GetProcessMemoryInfo");
      }
    }

    initialized = 1;
  }

  if (!pGetMemInfo)
  {
    return 0;
  }

  pmc.cb = sizeof(pmc);

  if (!pGetMemInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
  {
    return 0;
  }

  out->private_bytes = (u64)pmc.PrivateUsage;
  out->working_set = (u64)pmc.WorkingSetSize;
  out->peak_working_set = (u64)pmc.PeakWorkingSetSize;

  return 1;
}

VAST_API VAST_INLINE i32 win32_vk_to_vast_key(i32 vk)
{
  if (vk >= '0' && vk <= '9')
  {
    return VAST_KEYBOARD_KEY_0 + (vk - '0');
  }

  if (vk >= 'A' && vk <= 'Z')
  {
    return VAST_KEYBOARD_KEY_A + (vk - 'A');
  }

  /* function keys (f1 - f12) */
  if (vk >= 0x70 && vk <= 0x7B)
  {
    return VAST_KEYBOARD_KEY_F1 + (vk - 0x70);
  }

  switch (vk)
  {
  case 0x11:
    return VAST_KEYBOARD_KEY_CONTROL;

  case 0x0D:
    return VAST_KEYBOARD_KEY_RETURN;

  case 0x20:
    return VAST_KEYBOARD_KEY_SPACE;

  case 0x10:
    return VAST_KEYBOARD_KEY_SHIFT;

  case 0x09:
    return VAST_KEYBOARD_KEY_TAB;

  case 0x12:
    return VAST_KEYBOARD_KEY_ALT;

  case 0x1B:
    return VAST_KEYBOARD_KEY_ESCAPE;

  case 0x25:
    return VAST_KEYBOARD_KEY_LEFT;

  case 0x26:
    return VAST_KEYBOARD_KEY_UP;

  case 0x27:
    return VAST_KEYBOARD_KEY_RIGHT;

  case 0x28:
    return VAST_KEYBOARD_KEY_DOWN;

  case 0xBB:
    return VAST_KEYBOARD_KEY_PLUS;

  case 0xBD:
    return VAST_KEYBOARD_KEY_MINUS;

  case 0xBC:
    return VAST_KEYBOARD_KEY_COMMA;

  case 0xBE:
    return VAST_KEYBOARD_KEY_POINT;
  }

  return -1;
}

VAST_API VAST_INLINE void win32_clip_cursor_to_window(void *window)
{
  RECT client_rect;
  POINT top_left;
  POINT bottom_right;

  GetClientRect(window, &client_rect);

  top_left.x = client_rect.left;
  top_left.y = client_rect.top;
  bottom_right.x = client_rect.right;
  bottom_right.y = client_rect.bottom;

  ClientToScreen(window, &top_left);
  ClientToScreen(window, &bottom_right);

  client_rect.left = top_left.x;
  client_rect.top = top_left.y;
  client_rect.right = bottom_right.x;
  client_rect.bottom = bottom_right.y;

  ClipCursor(&client_rect);
}

VAST_API VAST_INLINE i64 win32_window_callback(void *window, u32 message, u64 wParam, i64 lParam)
{
  win32_vast_state *state = (win32_vast_state *)GetWindowLongPtrA(window, GWLP_USERDATA);

  i64 result = 0;

  switch (message)
  {
  case WM_ERASEBKGND:
    return 1;
  case WM_ACTIVATE:
  case WM_ACTIVATEAPP:
  {
    u8 is_active;

    if (!state)
    {
      break;
    }

    if (message == WM_ACTIVATEAPP)
    {
      is_active = (wParam != 0) ? 1 : 0;
    }
    else
    {
      is_active = (LOWORD(wParam) != WA_INACTIVE) ? 1 : 0;
    }

    state->platform_state.window.active = is_active;

    if (state->platform_state.window.active && state->platform_state.window.window_mode != VAST_PLATFORM_WINDOW_MODE_WINDOWED)
    {
      win32_clip_cursor_to_window(window);
    }
    else
    {
      u32 k;

      for (k = 0; k < VAST_KEYBORD_KEYS_COUNT; ++k)
      {
        state->platform_state.input.keyboard.keys_is_down[k] = 0;
      }

      state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT] = 0;
      state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_MIDDLE] = 0;
      state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_RIGHT] = 0;

      /* Unclip cursor */
      ClipCursor(VAST_NULL);
    }
  }
  break;
  case WM_ENTERSIZEMOVE:
  {
    if (!state)
    {
      break;
    }

    ClipCursor(VAST_NULL);
  }
  break;
  case WM_EXITSIZEMOVE:
  {
    if (!state)
    {
      break;
    }

    if (state->platform_state.window.active && !state->platform_state.window.minimized && state->platform_state.window.window_mode != VAST_PLATFORM_WINDOW_MODE_WINDOWED)
    {
      win32_clip_cursor_to_window(window);
    }
  }
  break;
  case WM_CREATE:
  {
    CREATESTRUCTA *cs = (CREATESTRUCTA *)lParam;
    state = (win32_vast_state *)cs->lpCreateParams;
    SetWindowLongPtrA(window, GWLP_USERDATA, (i64)state);

    /* Setup raw input for mouse and keyboard */
    {
      RAWINPUTDEVICE rid[2] = {0};

      (void)RIDEV_INPUTSINK; /* Receive input even when not focused */

      rid[0].usUsagePage = 0x01;
      rid[0].usUsage = 0x06; /* Keyboard */
      rid[0].dwFlags = 0;    /* Receive input only when focused */
      rid[0].hwndTarget = window;

      rid[1].usUsagePage = 0x01;
      rid[1].usUsage = 0x02; /* Mouse */
      rid[1].dwFlags = 0;    /* Receive input only when focused */
      rid[1].hwndTarget = window;

      if (!RegisterRawInputDevices(rid, 2, sizeof(rid[0])))
      {
        win32_print("[win32] Failed to register RAWINPUT device\n");
      }
    }
  }
  break;
  case WM_CLOSE:
  case WM_QUIT:
  {
    if (!state)
    {
      break;
    }

    /* Unclip cursor */
    ClipCursor(VAST_NULL);

    state->platform_state.running = 0;
  }
  break;
  case WM_SIZE:
  {
    if (!state)
    {
      break;
    }

    if (wParam == SIZE_MINIMIZED)
    {
      state->platform_state.window.minimized = 1;

      /* Unclip cursor */
      ClipCursor(VAST_NULL);
    }
    else
    {
      state->platform_state.window.minimized = 0;
      state->platform_state.window.size_changed = 1;
      state->window_width_pending = (u16)(((u64)(lParam)) & 0xffff);          /* Low Word  */
      state->window_height_pending = (u16)((((u64)(lParam)) >> 16) & 0xffff); /* High Word */

      if (state->platform_state.window.window_mode != VAST_PLATFORM_WINDOW_MODE_WINDOWED)
      {
        win32_clip_cursor_to_window(window);
      }
    }
  }
  break;
  case WM_INPUT:
  {
    RAWINPUT raw;
    u32 raw_size;
    u32 result;

    if (!state || !state->platform_state.window.active || state->platform_state.window.minimized)
    {
      break;
    }

    raw_size = sizeof(raw);

    result = GetRawInputData(
        (RAWINPUT *)lParam,
        RID_INPUT,
        &raw,
        &raw_size,
        sizeof(RAWINPUTHEADER));

    if (result == (u32)-1 || result != sizeof(RAWINPUTHEADER) + (raw.header.dwType == RIM_TYPEKEYBOARD ? sizeof(RAWKEYBOARD) : sizeof(RAWMOUSE)))
    {
      break;
    }

    if (raw.header.dwType == RIM_TYPEKEYBOARD)
    {
      RAWKEYBOARD *keyboard = &raw.data.keyboard;

      u16 vKey = keyboard->VKey;

      if (vKey < 256)
      {
        /*key->was_down = key->is_down;*/
        i32 vast_key = win32_vk_to_vast_key(vKey);

        if (vast_key >= 0 && vast_key < VAST_KEYBORD_KEYS_COUNT)
        {
          state->platform_state.input.keyboard.keys_is_down[vast_key] = !(keyboard->Flags & RI_KEY_BREAK); /* 1 if pressed, 0 if released */
        }
      }
    }
    else if (raw.header.dwType == RIM_TYPEMOUSE)
    {
      RAWMOUSE *mouse = &raw.data.mouse;

      if ((mouse->usFlags & MOUSE_MOVE_ABSOLUTE) == 0)
      {
        state->platform_state.input.mouse.dx += mouse->lLastX;
        state->platform_state.input.mouse.dy -= mouse->lLastY;
      }
    }
  }
  break;
  case WM_CAPTURECHANGED:
  {
    if (!state)
    {
      break;
    }

    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT] = 0;
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_MIDDLE] = 0;
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_RIGHT] = 0;
  }
  break;
  case WM_DEVICECHANGE:
  {
    /* Check if a device notification arrived in order to find out when to requery XInput controller states */
    /* DBT_DEVNODES_CHANGED is the most reliable for USB plugging/unplugging */
    if (state && (wParam == DBT_DEVNODES_CHANGED || wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE))
    {
      state->controller_check_needed = 1;
    }
  }
  break;
  case WM_MOUSEMOVE:
  {
    if (!state)
    {
      break;
    }

    if (state->platform_state.window.active && !state->platform_state.window.minimized)
    {
      i32 client_x = (i32)(i16)((u16)(((u64)(lParam)) & 0xffff));
      i32 client_y = (i32)(i16)((u16)((((u64)(lParam)) >> 16) & 0xffff));

      state->platform_state.input.mouse.x = client_x;
      state->platform_state.input.mouse.y = (i32)state->platform_state.window.height - 1 - client_y;
    }
  }
  break;
  case WM_MOUSEWHEEL:
  {
    i16 wheelDelta;

    if (!state)
    {
      break;
    }

    wheelDelta = ((i16)(((u64)(wParam) >> 16) & 0xffff));
    state->platform_state.input.mouse.scroll += (f32)wheelDelta / (f32)WHEEL_DELTA;
  }
  break;
  case WM_LBUTTONDOWN:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT] = 1;
    break;
  case WM_LBUTTONUP:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT] = 0;
    break;
  case WM_MBUTTONDOWN:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_MIDDLE] = 1;
    break;
  case WM_MBUTTONUP:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_MIDDLE] = 0;
    break;
  case WM_RBUTTONDOWN:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_RIGHT] = 1;
    break;
  case WM_RBUTTONUP:
    state->platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_RIGHT] = 0;
    break;
  case WM_SYSCOMMAND:
  {
    /* Avoid that F10 key pauses application window */
    if ((wParam & 0xFFF0) == SC_KEYMENU)
    {
      return 0;
    }

    return DefWindowProcA(window, message, wParam, lParam);
  }
  break;
  default:
  {
    result = DefWindowProcA(window, message, wParam, lParam);
  }
  break;
  }

  return (result);
}

VAST_API void win32_window_enter_fullscreen(win32_vast_state *state)
{
  i32 dwStyle = GetWindowLongA(state->window_handle, GWL_STYLE);

  if (dwStyle & WS_OVERLAPPEDWINDOW)
  {
    if (GetWindowPlacement(state->window_handle, &state->g_wpPrev))
    {
      MONITORINFO mi;
      mi.cbSize = sizeof(mi);

      GetMonitorInfoA(MonitorFromWindow(state->window_handle, MONITOR_DEFAULTTONEAREST), &mi);
      SetWindowLongA(state->window_handle, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);

      SetWindowPos(
          state->window_handle, HWND_TOP,
          mi.rcMonitor.left, mi.rcMonitor.top,
          mi.rcMonitor.right - mi.rcMonitor.left,
          mi.rcMonitor.bottom - mi.rcMonitor.top,
          SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);

      state->window_width_pending = (u32)(mi.rcMonitor.right - mi.rcMonitor.left);
      state->window_height_pending = (u32)(mi.rcMonitor.bottom - mi.rcMonitor.top);
      state->platform_state.window.size_changed = 1;
    }
  }
}

VAST_API void win32_window_enter_borderless(win32_vast_state *state)
{
  if (GetWindowPlacement(state->window_handle, &state->g_wpPrev))
  {
    i32 dwStyle = GetWindowLongA(state->window_handle, GWL_STYLE);

    MONITORINFO mi;
    mi.cbSize = sizeof(mi);

    GetMonitorInfoA(MonitorFromWindow(state->window_handle, MONITOR_DEFAULTTONEAREST), &mi);
    SetWindowLongA(state->window_handle, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);

    SetWindowPos(
        state->window_handle, HWND_TOP,
        mi.rcMonitor.left, mi.rcMonitor.top,
        mi.rcMonitor.right - mi.rcMonitor.left,
        mi.rcMonitor.bottom - mi.rcMonitor.top,
        SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);

    state->window_width_pending = (u32)(mi.rcMonitor.right - mi.rcMonitor.left);
    state->window_height_pending = (u32)(mi.rcMonitor.bottom - mi.rcMonitor.top);
    state->platform_state.window.size_changed = 1;
  }
}

VAST_API void win32_window_enter_windowed(win32_vast_state *state)
{
  i32 dwStyle = GetWindowLongA(state->window_handle, GWL_STYLE);

  if (!(dwStyle & WS_OVERLAPPEDWINDOW))
  {
    RECT rect;

    SetWindowLongA(state->window_handle, GWL_STYLE, WS_OVERLAPPEDWINDOW);
    SetWindowPlacement(state->window_handle, &state->g_wpPrev);
    SetWindowPos(state->window_handle, VAST_NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    GetClientRect(state->window_handle, &rect);

    state->window_width_pending = (u32)(rect.right - rect.left);
    state->window_height_pending = (u32)(rect.bottom - rect.top);
    state->platform_state.window.size_changed = 1;
  }
  else
  {
    /* resize windowed mode */
    RECT rect = {0};
    rect.right = (i32)state->platform_state.window.width;
    rect.bottom = (i32)state->platform_state.window.height;

    AdjustWindowRect(&rect, (u32)GetWindowLongA(state->window_handle, GWL_STYLE), 0);
    SetWindowPos(state->window_handle, VAST_NULL, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
  }
}

VAST_API u8 win32_direct_sound_initialize(win32_vast_state *win32_state)
{
  IDirectSound *DirectSound = 0;
  WAVEFORMATEX WaveFormat = {0};

  if (!win32_direct_sound_load() || !DirectSoundCreate || DS_FAILED(DirectSoundCreate(0, &DirectSound, 0)))
  {
    return 0;
  }

  WaveFormat.wFormatTag = WAVE_FORMAT_PCM;
  WaveFormat.nChannels = 2;
  WaveFormat.nSamplesPerSec = (u32)win32_state->sound_output.SamplesPerSecond;
  WaveFormat.wBitsPerSample = 16;
  WaveFormat.nBlockAlign = (u16)((WaveFormat.nChannels * WaveFormat.wBitsPerSample) / 8);
  WaveFormat.nAvgBytesPerSec = WaveFormat.nSamplesPerSec * WaveFormat.nBlockAlign;
  WaveFormat.cbSize = 0;

  if (DS_SUCCEEDED(DirectSound->lpVtbl->SetCooperativeLevel(DirectSound, win32_state->window_handle, DSSCL_PRIORITY)))
  {
    DSBUFFERDESC BufferDescription = {0};
    IDirectSoundBuffer *PrimaryBuffer = 0;

    BufferDescription.dwSize = sizeof(BufferDescription);
    BufferDescription.dwFlags = DSBCAPS_PRIMARYBUFFER;

    if (DS_SUCCEEDED(DirectSound->lpVtbl->CreateSoundBuffer(DirectSound, &BufferDescription, &PrimaryBuffer, 0)))
    {
      PrimaryBuffer->lpVtbl->SetFormat(PrimaryBuffer, &WaveFormat);
    }
  }

  {
    DSBUFFERDESC BufferDescription = {0};
    BufferDescription.dwSize = sizeof(BufferDescription);
    BufferDescription.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS;
    BufferDescription.dwBufferBytes = (u32)win32_state->sound_output.SecondaryBufferSize;
    BufferDescription.lpwfxFormat = &WaveFormat;

    if (DS_FAILED(DirectSound->lpVtbl->CreateSoundBuffer(DirectSound, &BufferDescription, &win32_state->GlobalSecondaryBuffer, 0)))
    {
      win32_print("[win32][error] DirectSound secondary buffer creation failed!\n");
      return 0;
    }
  }

  return 1;
}

VAST_API void win32_direct_sound_buffer_clear(win32_vast_state *win32_state)
{
  void *Region1 = 0;
  u32 Region1Size = 0;
  void *Region2 = 0;
  u32 Region2Size = 0;

  if (!win32_state->GlobalSecondaryBuffer)
  {
    return;
  }

  if (DS_SUCCEEDED(win32_state->GlobalSecondaryBuffer->lpVtbl->Lock(win32_state->GlobalSecondaryBuffer, 0, win32_state->sound_output.SecondaryBufferSize, &Region1, &Region1Size, &Region2, &Region2Size, 0)))
  {
    u8 *DestSample = (u8 *)Region1;
    u32 ByteIndex;

    for (ByteIndex = 0; ByteIndex < Region1Size; ++ByteIndex)
    {
      *DestSample++ = 0;
    }

    DestSample = (u8 *)Region2;

    for (ByteIndex = 0; ByteIndex < Region2Size; ++ByteIndex)
    {
      *DestSample++ = 0;
    }

    win32_state->GlobalSecondaryBuffer->lpVtbl->Unlock(win32_state->GlobalSecondaryBuffer, Region1, Region1Size, Region2, Region2Size);
  }
}

VAST_API void win32_direct_sound_buffer_prepare(win32_vast_state *win32_state)
{
  i32 PosResult = win32_state->GlobalSecondaryBuffer->lpVtbl->GetCurrentPosition(win32_state->GlobalSecondaryBuffer, &win32_state->PlayCursor, &win32_state->WriteCursor);

  if (PosResult == (i32)DSERR_BUFFERLOST)
  {
    win32_state->GlobalSecondaryBuffer->lpVtbl->Restore(win32_state->GlobalSecondaryBuffer);
    win32_direct_sound_buffer_clear(win32_state);

    win32_state->SoundIsValid = 0;
    PosResult = win32_state->GlobalSecondaryBuffer->lpVtbl->GetCurrentPosition(win32_state->GlobalSecondaryBuffer, &win32_state->PlayCursor, &win32_state->WriteCursor);
  }

  if (DS_SUCCEEDED(PosResult))
  {
    u32 BytesPerSample = (u32)win32_state->sound_output.BytesPerSample;
    u32 AlignedPlayCursor = (win32_state->PlayCursor / BytesPerSample) * BytesPerSample;
    u32 AlignedWriteCursor = (win32_state->WriteCursor / BytesPerSample) * BytesPerSample;
    u32 TargetCursor;

    if (!win32_state->SoundIsValid)
    {
      win32_state->sound_output.RunningSampleIndex = AlignedWriteCursor / BytesPerSample;
      win32_state->SoundIsValid = 1;
    }

    win32_state->ByteToLock = (win32_state->sound_output.RunningSampleIndex * BytesPerSample) % win32_state->sound_output.SecondaryBufferSize;
    TargetCursor = (AlignedPlayCursor + win32_state->sound_output.SafetyBytes) % win32_state->sound_output.SecondaryBufferSize;

    if (win32_state->ByteToLock > TargetCursor)
    {
      win32_state->BytesToWrite = (win32_state->sound_output.SecondaryBufferSize - win32_state->ByteToLock) + TargetCursor;
    }
    else
    {
      win32_state->BytesToWrite = TargetCursor - win32_state->ByteToLock;
    }

    win32_state->BytesToWrite = (win32_state->BytesToWrite / BytesPerSample) * BytesPerSample;

    if (win32_state->BytesToWrite > 0)
    {
      /* Set platform sound samples count */
      win32_state->platform_state.sound.samples_count = win32_state->BytesToWrite / BytesPerSample;
    }
  }
}

VAST_API void win32_direct_sound_buffer_fill(win32_vast_state *win32_state)
{
  void *Region1 = 0;
  u32 Region1Size = 0;
  void *Region2 = 0;
  u32 Region2Size = 0;
  i32 LockResult;

  if (!win32_state->GlobalSecondaryBuffer || win32_state->BytesToWrite == 0)
  {
    return;
  }

  LockResult = win32_state->GlobalSecondaryBuffer->lpVtbl->Lock(win32_state->GlobalSecondaryBuffer, win32_state->ByteToLock, win32_state->BytesToWrite, &Region1, &Region1Size, &Region2, &Region2Size, 0);

  if (LockResult == (i32)DSERR_BUFFERLOST)
  {
    win32_state->GlobalSecondaryBuffer->lpVtbl->Restore(win32_state->GlobalSecondaryBuffer);
    win32_direct_sound_buffer_clear(win32_state);
    LockResult = win32_state->GlobalSecondaryBuffer->lpVtbl->Lock(win32_state->GlobalSecondaryBuffer, win32_state->ByteToLock, win32_state->BytesToWrite, &Region1, &Region1Size, &Region2, &Region2Size, 0);
  }

  if (DS_SUCCEEDED(LockResult))
  {
    u32 Region1SampleCount = Region1Size / (u32)win32_state->sound_output.BytesPerSample;
    i16 *DestSample = (i16 *)Region1;
    i16 *SourceSample = win32_state->platform_state.sound.samples;
    u32 SampleIndex;

    for (SampleIndex = 0; SampleIndex < Region1SampleCount; ++SampleIndex)
    {
      *DestSample++ = *SourceSample++;
      *DestSample++ = *SourceSample++;
      ++win32_state->sound_output.RunningSampleIndex;
    }

    {
      u32 Region2SampleCount = Region2Size / (u32)win32_state->sound_output.BytesPerSample;

      DestSample = (i16 *)Region2;

      for (SampleIndex = 0; SampleIndex < Region2SampleCount; ++SampleIndex)
      {
        *DestSample++ = *SourceSample++;
        *DestSample++ = *SourceSample++;
        ++win32_state->sound_output.RunningSampleIndex;
      }
    }

    win32_state->GlobalSecondaryBuffer->lpVtbl->Unlock(win32_state->GlobalSecondaryBuffer, Region1, Region1Size, Region2, Region2Size);
  }
}

#ifndef VAST_RELEASE
VAST_API u8 win32_load_application(win32_vast_state *state)
{
  s8 *dllTempName = "vast_temp.dll";

  win32_print("[win32] load application: ");
  win32_print(dllTempName);
  win32_print("\n");

  if (state->application.hDLL != VAST_NULL)
  {
    if (!FreeLibrary(state->application.hDLL))
    {
      win32_print("[win32][error] cannot free library: ");
      win32_print(dllTempName);
      win32_print("\n");
      return 0;
    }
    state->application.hDLL = VAST_NULL;
  }

  if (!CopyFileA(state->application.dllName, dllTempName, 0))
  {
    win32_print("[win32][error] cannot copy file: ");
    win32_print(state->application.dllName);
    win32_print("\n");
    return 0;
  }

  state->application.hDLL = LoadLibraryA(dllTempName);
  state->application.lastWriteTime = win32_file_mod_time(state->application.dllName);

  if (!state->application.hDLL)
  {
    return 0;
  }

  /* FIX for ERROR: ISO C forbids conversion of object pointer to function pointer type*/
  /* https://pubs.opengroup.org/onlinepubs/009695399/functions/dlsym.html */
  *(void **)(&vast_update) = GetProcAddress(state->application.hDLL, "vast_update");

  if (!vast_update)
  {
    win32_print("[win32][error] cannot load 'vast_update' process address!\n");
    return 0;
  }

  return 1;
}
#endif

/* #############################################################################
 * # [SECTION] OpenGL Context Creation and Shader Management
 * #############################################################################
 */
static u32 win32_opengl_failed_function_load_count = 0;

VAST_API PROC win32_opengl_load_function(s8 *name)
{
  static void *win32_opengl_lib = 0;

  PROC gl_function;

  if (!win32_opengl_lib)
  {
    win32_opengl_lib = LoadLibraryA("opengl32.dll");

    if (!win32_opengl_lib)
    {
      return VAST_NULL;
    }
  }

  if (!wglGetProcAddress)
  {
    *(void **)(&wglGetProcAddress) = GetProcAddress(win32_opengl_lib, "wglGetProcAddress");

    if (!wglGetProcAddress)
    {
      win32_print("[opengl][fatal]: cannot load wglGetProcAddress!\n");
      FreeLibrary(win32_opengl_lib);
      win32_opengl_lib = VAST_NULL;
      return VAST_NULL;
    }
  }

  gl_function = wglGetProcAddress(name);

  /* Some GPU drivers do not return a valid null pointer if requested OpenGL function is not available */
  if (gl_function == (PROC)0 || gl_function == (PROC)0x1 || gl_function == (PROC)0x2 || gl_function == (PROC)0x3 || gl_function == (PROC)-1)
  {
    void *object_ptr = (void *)GetProcAddress(win32_opengl_lib, name);
    gl_function = *(PROC *)&object_ptr;
  }

  if (gl_function == (PROC)0)
  {
    win32_print("[opengl] \"");
    win32_print(name);
    win32_print("\" not found!\n");

    win32_opengl_failed_function_load_count++;
  }

  return gl_function;
}

VAST_API VAST_INLINE i32 win32_opengl_create_context(win32_vast_state *state)
{
  void *window_instance = GetModuleHandleA(0);
  WNDCLASSA window_class = {0};
  u32 window_style = WS_CAPTION | WS_SYSMENU | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_THICKFRAME;
  RECT rect = {0};

  void *fake_window;
  void *fake_device_context;
  void *fake_rc;
  i32 fake_pixel_format;
  PIXELFORMATDESCRIPTOR fake_pfd = {0};

  window_class.style = CS_OWNDC;
  window_class.lpfnWndProc = win32_window_callback;
  window_class.hInstance = window_instance;
  window_class.hCursor = LoadCursorA(0, IDC_ARROW);
  window_class.hIcon = LoadIconA(window_instance, MAKEINTRESOURCEA(1));
  window_class.hbrBackground = 0;
  window_class.lpszClassName = state->platform_state.window.title;

  if (!RegisterClassA(&window_class))
  {
    return 0;
  }

  fake_window = CreateWindowExA(
      0,
      window_class.lpszClassName,
      window_class.lpszClassName,
      WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
      0, 0,
      1, 1,
      0, 0,
      window_instance, 0);

  if (!fake_window)
  {
    return 0;
  }

  fake_device_context = GetDC(fake_window);

  fake_pfd.nSize = sizeof(fake_pfd);
  fake_pfd.nVersion = 1;
  fake_pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
  fake_pfd.iPixelType = PFD_TYPE_RGBA;
  fake_pfd.cColorBits = 32;
  fake_pfd.cAlphaBits = 8;
  fake_pfd.cDepthBits = 24;

  fake_pixel_format = ChoosePixelFormat(fake_device_context, &fake_pfd);

  if (!fake_pixel_format || !SetPixelFormat(fake_device_context, fake_pixel_format, &fake_pfd))
  {
    return 0;
  }

  /* Load wglCreateContext, wglMakeCurrent first */
  win32_wgl_load_functions_core(win32_opengl_load_function);

  if (win32_opengl_failed_function_load_count > 0)
  {
    win32_print("[opengl] Some of the required WGL Core functions are not available on your machine (see log file)!\n");
    return 0;
  }

  fake_rc = wglCreateContext(fake_device_context);

  if (!fake_rc || !wglMakeCurrent(fake_device_context, fake_rc))
  {
    return 0;
  }

  rect.right = (i32)state->platform_state.window.width;
  rect.bottom = (i32)state->platform_state.window.height;
  AdjustWindowRect(&rect, window_style, 0);

  state->window_handle = CreateWindowExA(
      0,
      window_class.lpszClassName,
      window_class.lpszClassName,
      window_style,
      0, 0,
      rect.right - rect.left,
      rect.bottom - rect.top,
      0, 0,
      window_instance,
      state /* Pass pointer to user data to the window callback */
  );

  if (!state->window_handle)
  {
    return 0;
  }

  /* Modal window */
  SetWindowPos(state->window_handle, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);

  state->device_context = GetDC(state->window_handle);

  if (!state->device_context)
  {
    return 0;
  }

  /* Load other wgl functions for creating the context */
  win32_wgl_load_functions_context(win32_opengl_load_function);

  if (win32_opengl_failed_function_load_count > 0)
  {
    win32_print("[opengl] Some of the required WGL Context functions are not available on your machine (see log file)!\n");
    return 0;
  }

  /* Set Pixel Format */
  {
    i32 pixel_attributes[] = {
        WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
        WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
        WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
        WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
        WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
        WGL_COLOR_BITS_ARB, 32,
        WGL_ALPHA_BITS_ARB, 8,
        WGL_DEPTH_BITS_ARB, 24,
        WGL_STENCIL_BITS_ARB, 8,
        0};

    i32 pixel_format_id;
    u32 num_formats;

    if (!wglChoosePixelFormatARB(state->device_context, pixel_attributes, 0, 1, &pixel_format_id, &num_formats) || !num_formats)
    {
      return 0;
    }

    if (!SetPixelFormat(state->device_context, pixel_format_id, 0))
    {
      win32_print("[opengl] Cannot set pixel format!\n");
      return 0;
    }
  }

  /* Create the OpenGL context */
  {
    i32 context_attributes[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
        WGL_CONTEXT_MINOR_VERSION_ARB, 3,
        WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB,
        WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
        0};

    void *rc = wglCreateContextAttribsARB(state->device_context, 0, context_attributes);

    wglMakeCurrent(0, 0);
    wglDeleteContext(fake_rc);
    ReleaseDC(fake_window, fake_device_context);
    DestroyWindow(fake_window);

    if (!rc || !wglMakeCurrent(state->device_context, rc))
    {
      return 0;
    }

    /* Load common opengl functions (platform independant) */
    vast_opengl_load_functions(win32_opengl_load_function, &state->platform_state.graphics.opengl);

    if (win32_opengl_failed_function_load_count > 0)
    {
      win32_print("[opengl] Some of the required OpenGL functions are not available on your machine (see log file)!\n");
      return 0;
    }
  }

  /* Disable VSync */
  if (wglSwapIntervalEXT)
  {
    if (!wglSwapIntervalEXT(0))
    {
      win32_print("[opengl] wglSwapIntervalEXT(0) failed!\n");
    }

    state->platform_state.graphics.vsync_available = 1;
    state->platform_state.graphics.vsync_enabled = wglGetSwapIntervalEXT ? (u8)wglGetSwapIntervalEXT() == 1 : 0;
  }
  else
  {
    state->platform_state.graphics.vsync_available = 0;
    state->platform_state.graphics.vsync_enabled = 0;

    win32_print("[opengl] wglSwapIntervalEXT not available!\n");
  }

  /* Get opengl capabilities */
  {
    vast_opengl_api *gl = &state->platform_state.graphics.opengl;

    state->platform_state.graphics.opengl.gl_vendor = (s8 *)gl->glGetString(GL_VENDOR);
    state->platform_state.graphics.opengl.gl_renderer = (s8 *)gl->glGetString(GL_RENDERER);
    state->platform_state.graphics.opengl.gl_version = (s8 *)gl->glGetString(GL_VERSION);
    state->platform_state.graphics.opengl.gl_shading_language_version = (s8 *)gl->glGetString(GL_SHADING_LANGUAGE_VERSION);

    if (!state->platform_state.graphics.opengl.gl_vendor)
    {
      state->platform_state.graphics.opengl.gl_vendor = "unknown";
    }

    if (!state->platform_state.graphics.opengl.gl_renderer)
    {
      state->platform_state.graphics.opengl.gl_renderer = "unknown";
    }

    if (!state->platform_state.graphics.opengl.gl_version)
    {
      state->platform_state.graphics.opengl.gl_version = "unknown";
    }

    if (!state->platform_state.graphics.opengl.gl_shading_language_version)
    {
      state->platform_state.graphics.opengl.gl_shading_language_version = "unknown";
    }

    gl->glGetIntegerv(GL_CONTEXT_PROFILE_MASK, &state->platform_state.graphics.opengl.gl_context_profile_mask);
    gl->glGetIntegerv(GL_NUM_EXTENSIONS, &state->platform_state.graphics.opengl.gl_num_extensions);
    gl->glGetIntegerv(GL_MAX_TEXTURE_SIZE, &state->platform_state.graphics.opengl.gl_max_texture_size);
    gl->glGetIntegerv(GL_MAX_3D_TEXTURE_SIZE, &state->platform_state.graphics.opengl.gl_max_3d_texture_size);
    gl->glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &state->platform_state.graphics.opengl.gl_max_array_texture_layer);
    gl->glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &state->platform_state.graphics.opengl.gl_max_texture_image_units);
  }

  /* Print opengl information */
  {
    s8 buffer[1024] = {0};
    vast_sb sb = {0};

    sb.size = sizeof(buffer);
    sb.buffer = buffer;

    vast_sb_s8(&sb, "[opengl] gl_vendor                  : ");
    vast_sb_s8(&sb, state->platform_state.graphics.opengl.gl_vendor);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_renderer                : ");
    vast_sb_s8(&sb, state->platform_state.graphics.opengl.gl_renderer);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_version                 : ");
    vast_sb_s8(&sb, state->platform_state.graphics.opengl.gl_version);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_shading_language_version: ");
    vast_sb_s8(&sb, state->platform_state.graphics.opengl.gl_shading_language_version);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_context_profile_mask    : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_context_profile_mask);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_num_extensions          : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_num_extensions);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_max_texture_size        : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_max_texture_size);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_max_3d_texture_size     : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_max_3d_texture_size);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_max_array_texture_layer : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_max_array_texture_layer);
    vast_sb_s8(&sb, "\n");

    vast_sb_s8(&sb, "[opengl] gl_max_texture_image_units : ");
    vast_sb_i32(&sb, state->platform_state.graphics.opengl.gl_max_texture_image_units);
    vast_sb_s8(&sb, "\n");

    win32_print(sb.buffer);
  }

  if ((state->platform_state.graphics.opengl.gl_context_profile_mask & GL_CONTEXT_CORE_PROFILE_BIT) == 0)
  {
    win32_print("[opengl][error] OpenGL core profile required but not found! (GL_CONTEXT_CORE_PROFILE_BIT)\n");
    return 0;
  }

  return 1;
}

/* #############################################################################
 * # [SECTION] Main Entry Point
 * #############################################################################
 */
VAST_API i32 win32_start(i32 argc, u8 **argv)
{
  win32_vast_state state = {0};

  state.application.dllName = (argv && argc > 1) ? (s8 *)argv[1] : "vast_dev.dll";

  state.platform_state.running = 1;
  state.platform_state.window.title = "vast v0.1 (F1=Debug UI, F2=Screen Recording, R=Reset, P=Pause, F9=Borderless, F11=Fullscreen)";
  state.platform_state.timing.frame_rate_target = 60; /* 60 FPS, 0 = unlimited */
  state.controller_check_needed = 1;                  /* By default we have to query first XInput state */

  /* Platform API setup */
  state.platform_state.api.io_print = win32_print;
  state.platform_state.api.io_file_size = win32_file_size;
  state.platform_state.api.io_file_mod_signature = win32_file_mod_signature;
  state.platform_state.api.io_file_read = win32_file_read;
  state.platform_state.api.io_file_write = win32_file_write;
  state.platform_state.api.time_ms_current = win32_time_ms_current;

  /* Platform Window setup */
  state.platform_state.window.active = 1;
  state.platform_state.window.minimized = 0;
  state.platform_state.window.width = 800;
  state.platform_state.window.height = 600;
  state.platform_state.window.clear_color_r = 0.1f;
  state.platform_state.window.clear_color_g = 0.1f;
  state.platform_state.window.clear_color_b = 0.1f;

  /* Platform Memory Setup */
  state.platform_state.memory.size = 1024 * 1024 * 16; /* 16 MB */
  state.platform_state.memory.data = VirtualAlloc(0, state.platform_state.memory.size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

  if (!state.platform_state.memory.data)
  {
    win32_print("[win32][error] Cannot allocate memory for application (VirtualAlloc)!\n");
    return 1;
  }

  (void)vast_sb_f64;
  (void)vast_sb_s8_pad;

/******************************/
/* Load application once      */
/******************************/
#ifndef VAST_RELEASE
  if (!win32_load_application(&state))
  {
    win32_print("[win32][error] Could not load application dll '");
    win32_print(state.application.dllName);
    win32_print("' !\n");
    return 1;
  }
#endif

  /******************************/
  /* Set Process Priorities     */
  /******************************/
  if (!win32_enable_high_priority())
  {
    win32_print("[win32][warning] Failed to set high priority process\n");
  }

  /******************************/
  /* Set DPI aware mode         */
  /******************************/
  if (!win32_enable_dpi_awareness())
  {
    win32_print("[win32][warning] Cannot set DPI awareness\n");
  }

  /******************************/
  /* HighRes timer for Sleep(1) */
  /******************************/
  if (!win32_enable_high_resolution_timer())
  {
    win32_print("[win32][warning] Cannot set win32 high resolution timer using Winmm.dll (timeBeginPeriod)\n");
  }

  /******************************/
  /* Load XInput Controller     */
  /******************************/
  if (!win32_xinput_load())
  {
    win32_print("[win32][warning] Could not load XInput (xinput1_4.dll, xinput1_3.dll or xinput9_1_0.dll)! XInput gamepads/controllers (e.g. XBOX) are not functional.\n");
  }

  /******************************/
  /* Window and OpenGL context  */
  /******************************/
  if (!win32_opengl_create_context(&state))
  {
    win32_print("[win32][error] Could not create opengl context!\n");
    return 1;
  }

  /******************************/
  /* Load DirectSound           */
  /******************************/
  {
    state.sound_output.SamplesPerSecond = 48000;
    state.sound_output.RunningSampleIndex = 0;
    state.sound_output.BytesPerSample = sizeof(i16) * 2;
    state.sound_output.SecondaryBufferSize = (u32)(state.sound_output.SamplesPerSecond * state.sound_output.BytesPerSample);
    state.sound_output.SafetyBytes = (u32)((state.sound_output.SamplesPerSecond * state.sound_output.BytesPerSample / 10));

    if (!win32_direct_sound_initialize(&state))
    {
      state.platform_state.sound.active = 0;
      win32_print("[win32][warning] Could not load DirectSound (dsound.dll)! Sound playback is not supported.\n");
    }
    else
    {
      win32_direct_sound_buffer_clear(&state);

      if (state.GlobalSecondaryBuffer)
      {
        state.GlobalSecondaryBuffer->lpVtbl->Play(state.GlobalSecondaryBuffer, 0, 0, DSBPLAY_LOOPING);
      }

      /* Setup platform sound buffer */
      state.platform_state.sound.active = 1;
      state.platform_state.sound.samples_per_second = (u32)state.sound_output.SamplesPerSecond;
      state.platform_state.sound.samples = (i16 *)VirtualAlloc(0, state.sound_output.SecondaryBufferSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

      if (!state.platform_state.sound.samples)
      {
        state.platform_state.sound.active = 0;
        win32_print("[win32][error] Cannot allocate audio samples!\n");
      }
    }
  }

  /* Avoid clear color flickering */
  state.platform_state.graphics.opengl.glViewport(0, 0, (i32)state.platform_state.window.width, (i32)state.platform_state.window.height);
  state.platform_state.graphics.opengl.glClearColor(state.platform_state.window.clear_color_r, state.platform_state.window.clear_color_g, state.platform_state.window.clear_color_b, state.platform_state.window.clear_color_a);
  state.platform_state.graphics.opengl.glDisable(GL_FRAMEBUFFER_SRGB);
  state.platform_state.graphics.opengl.glDisable(GL_MULTISAMPLE);
  state.platform_state.graphics.opengl.glClear(GL_COLOR_BUFFER_BIT);

  SwapBuffers(state.device_context);

  /* Make the window visible */
  ShowWindow(state.window_handle, SW_SHOW);

  {
    i64 perf_freq;
    i64 time_start;
    i64 time_start_fps_cap;
    i64 time_last;

    state.thread_count = win32_process_thread_count();

    QueryPerformanceFrequency(&perf_freq);
    QueryPerformanceCounter(&time_start);
    QueryPerformanceCounter(&time_start_fps_cap);

    time_last = time_start;

    while (state.platform_state.running)
    {
      i64 time_now;

      /******************************/
      /* Timing                     */
      /******************************/
      {
        QueryPerformanceCounter(&time_now);

        state.platform_state.timing.time_delta = (f64)(time_now - time_last) / (f64)perf_freq;
        state.platform_state.timing.time_elapsed = (f64)(time_now - time_start) / (f64)perf_freq;

        time_last = time_now;

        if (state.platform_state.timing.time_delta > 0.0)
        {
          state.platform_state.timing.frame_rate = 1.0 / state.platform_state.timing.time_delta;
        }
      }

      /******************************/
      /* Idle when window minimized */
      /******************************/
      if (state.platform_state.window.minimized)
      {
        MSG msg;
        i32 res = GetMessageA(&msg, 0, 0, 0);

        if (res <= 0)
        {
          state.platform_state.running = 0;
          break;
        }

        DispatchMessageA(&msg);
        continue;
      }

#ifndef VAST_RELEASE
      /******************************/
      /* Hot Reload Application     */
      /******************************/
      if (state.platform_state.timing.frame_count % 30 == 0)
      {
        FILETIME ddlFtCurrent = win32_file_mod_time(state.application.dllName);

        if (CompareFileTime(&ddlFtCurrent, &state.application.lastWriteTime) != 0)
        {
          win32_load_application(&state);
          state.platform_state.application_initialized = 0;
        }
      }
#endif

      /******************************/
      /* Input Processing           */
      /******************************/
      {
        MSG message = {0};

        u64 *src = (u64 *)state.platform_state.input.keyboard.keys_is_down;
        u64 *dst = (u64 *)state.platform_state.input.keyboard.keys_was_down;

        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;

        state.platform_state.input.mouse.keys_was_down[VAST_MOUSE_KEY_LEFT] = state.platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT];
        state.platform_state.input.mouse.keys_was_down[VAST_MOUSE_KEY_MIDDLE] = state.platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_MIDDLE];
        state.platform_state.input.mouse.keys_was_down[VAST_MOUSE_KEY_RIGHT] = state.platform_state.input.mouse.keys_is_down[VAST_MOUSE_KEY_RIGHT];
        state.platform_state.input.mouse.dx = 0;
        state.platform_state.input.mouse.dy = 0;
        state.platform_state.input.mouse.scroll = 0;

        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
        {
          if (message.message == WM_QUIT)
          {
            /* Unclip cursor */
            ClipCursor(VAST_NULL);

            state.platform_state.running = 0;
            break;
          }

          DispatchMessageA(&message);
        }
      }

      /******************************/
      /* XInput Controller          */
      /******************************/
      if (XInputGetState)
      {

        /* If we recieve a WM_DEVICECHANGE message (hardware connected or disconnected to machine)
         * we need to check again the XInput Controller state.
         */
        if (state.controller_check_needed)
        {
          u8 i = 0;

          XINPUT_STATE xinput_state = {0};

          state.platform_state.input.controller.connected = 0;

          for (i = 0; i < XINPUT_USER_MAX_COUNT; ++i)
          {
            u32 result = XInputGetState(i, &xinput_state);

            if (result == 0)
            {
              state.controller_id = i;
              state.platform_state.input.controller.connected = 1;
              break;
            }
          }

          state.controller_check_needed = 0;
        }

        if (state.platform_state.input.controller.connected)
        {
          XINPUT_STATE xinput_state = {0};

          u32 result = XInputGetState(state.controller_id, &xinput_state);

          if (result == 0)
          {
            XINPUT_GAMEPAD *gp = &xinput_state.Gamepad;
            state.platform_state.input.controller.button_a = (gp->wButtons & XINPUT_GAMEPAD_A) ? 1 : 0;
            state.platform_state.input.controller.button_b = (gp->wButtons & XINPUT_GAMEPAD_B) ? 1 : 0;
            state.platform_state.input.controller.button_x = (gp->wButtons & XINPUT_GAMEPAD_X) ? 1 : 0;
            state.platform_state.input.controller.button_y = (gp->wButtons & XINPUT_GAMEPAD_Y) ? 1 : 0;
            state.platform_state.input.controller.shoulder_left = (gp->wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) ? 1 : 0;
            state.platform_state.input.controller.shoulder_right = (gp->wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) ? 1 : 0;
            state.platform_state.input.controller.dpad_up = (gp->wButtons & XINPUT_GAMEPAD_DPAD_UP) ? 1 : 0;
            state.platform_state.input.controller.dpad_down = (gp->wButtons & XINPUT_GAMEPAD_DPAD_DOWN) ? 1 : 0;
            state.platform_state.input.controller.dpad_left = (gp->wButtons & XINPUT_GAMEPAD_DPAD_LEFT) ? 1 : 0;
            state.platform_state.input.controller.dpad_right = (gp->wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) ? 1 : 0;
            state.platform_state.input.controller.start = (gp->wButtons & XINPUT_GAMEPAD_START) ? 1 : 0;
            state.platform_state.input.controller.back = (gp->wButtons & XINPUT_GAMEPAD_BACK) ? 1 : 0;
            state.platform_state.input.controller.stick_left = (gp->wButtons & XINPUT_GAMEPAD_LEFT_THUMB) ? 1 : 0;
            state.platform_state.input.controller.stick_right = (gp->wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) ? 1 : 0;
            state.platform_state.input.controller.trigger_left_value = win32_xinput_process_trigger(gp->bLeftTrigger);
            state.platform_state.input.controller.trigger_right_value = win32_xinput_process_trigger(gp->bRightTrigger);
            state.platform_state.input.controller.trigger_left = state.platform_state.input.controller.trigger_left_value > 0.0f ? 1 : 0;
            state.platform_state.input.controller.trigger_right = state.platform_state.input.controller.trigger_right_value > 0.0f ? 1 : 0;
            state.platform_state.input.controller.stick_left_x = win32_xinput_process_thumbstick(gp->sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
            state.platform_state.input.controller.stick_left_y = win32_xinput_process_thumbstick(gp->sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
            state.platform_state.input.controller.stick_right_x = win32_xinput_process_thumbstick(gp->sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
            state.platform_state.input.controller.stick_right_y = win32_xinput_process_thumbstick(gp->sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
          }
          else
          {
            state.controller_check_needed = 1;
            state.platform_state.input.controller.connected = 0;
          }
        }
      }

      /******************************/
      /* Handle Window modes        */
      /******************************/
      if (state.platform_state.window.window_mode_changed)
      {
        switch (state.platform_state.window.window_mode)
        {
        case VAST_PLATFORM_WINDOW_MODE_BORDERLESS:
          win32_window_enter_borderless(&state);
          break;
        case VAST_PLATFORM_WINDOW_MODE_FULLSCREEN:
          win32_window_enter_fullscreen(&state);
          break;
        default:
          win32_window_enter_windowed(&state);
          break;
        }

        state.platform_state.window.window_mode_changed = 0;
      }

      /******************************/
      /* Handle Window Size changes */
      /******************************/
      if (state.platform_state.window.size_changed)
      {
        state.platform_state.window.width = state.window_width_pending;
        state.platform_state.window.height = state.window_height_pending;
        state.platform_state.graphics.opengl.glViewport(0, 0, (i32)state.platform_state.window.width, (i32)state.platform_state.window.height);
        state.platform_state.window.size_changed = 0;

        if (state.platform_state.window.active && state.platform_state.window.window_mode != VAST_PLATFORM_WINDOW_MODE_WINDOWED)
        {
          win32_clip_cursor_to_window(state.window_handle);
        }
      }

      /******************************/
      /* Reset Timer (R)            */
      /******************************/
      if (state.platform_state.input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_R] && !state.platform_state.input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_R])
      {
        /* Reset iTime elapsed seconds on hot reload */
        QueryPerformanceCounter(&time_start);
        state.platform_state.timing.frame_count = 0;
      }

      /******************************/
      /* VSYNC Toggle               */
      /******************************/
      if (state.platform_state.graphics.vsync_available && state.platform_state.graphics.vsync_changed)
      {
        u8 vsync_enabled = state.platform_state.graphics.vsync_enabled;

        if (!wglSwapIntervalEXT(vsync_enabled))
        {
          state.platform_state.api.io_print("[opengl] failed to set swap interval\n");
        }

        if (vsync_enabled)
        {
          state.platform_state.timing.frame_rate_target = 0;

          if (wglGetSwapIntervalEXT && wglGetSwapIntervalEXT() == 0)
          {
            MessageBoxA(
                state.window_handle,
                "VSync could not be enabled, even though the required WGL extension is available.\n\n"
                "Your graphics driver may be overriding the application's VSync settings. "
                "Please check your graphics card control panel and ensure that VSync is not disabled or forced off.",
                "Unable to Enable VSync!",
                0x00004000L);
          }
        }
        else
        {
          state.platform_state.timing.frame_rate_target = 60;
        }

        state.platform_state.graphics.vsync_changed = 0;
      }

      /******************************/
      /* Main Application Logic     */
      /******************************/
      {
        state.PlayCursor = 0;
        state.WriteCursor = 0;
        state.ByteToLock = 0;
        state.BytesToWrite = 0;
        state.platform_state.sound.samples_count = 0;

        if (state.platform_state.sound.active)
        {
          win32_direct_sound_buffer_prepare(&state);
        }

        /******************************/
        /* Call Application           */
        /******************************/
        vast_update(&state.platform_state);

        if (state.platform_state.sound.active)
        {
          win32_direct_sound_buffer_fill(&state);
        }
      }

      /* Application updated the window size */
      if (state.platform_state.window.size_changed)
      {
        state.window_width_pending = state.platform_state.window.width;
        state.window_height_pending = state.platform_state.window.height;
      }

      /* Application updated the window clear color */
      if (state.platform_state.window.clear_color_changed)
      {
        state.platform_state.graphics.opengl.glClearColor(state.platform_state.window.clear_color_r, state.platform_state.window.clear_color_g, state.platform_state.window.clear_color_b, state.platform_state.window.clear_color_a);
        state.platform_state.window.clear_color_changed = 0;
      }

      /* Application updated the window title */
      if (state.platform_state.window.title_changed)
      {
        SetWindowTextA(state.window_handle, state.platform_state.window.title);
        state.platform_state.window.title_changed = 0;
      }

      /******************************/
      /* Swap Buffers               */
      /******************************/
      SwapBuffers(state.device_context);

      /* Print FPS */
      {
        static f64 fps_accumulator = 0.0;

        fps_accumulator += state.platform_state.timing.time_delta;

        if (fps_accumulator >= 2.0)
        {
          s8 tmp[32];
          vast_sb sb = {0};
          sb.size = sizeof(tmp);
          sb.buffer = tmp;

          vast_sb_s8(&sb, "[win32] fps: ");
          vast_sb_f64_pad(&sb, state.platform_state.timing.frame_rate, 4, 10, ' ', VAST_SB_PAD_LEFT);
          vast_sb_s8(&sb, "\n");

          win32_print(sb.buffer);

          fps_accumulator -= 2.0;
        }
      }

      /* Measure RAW FPS (rendering without cap)*/
      {
        i64 time_render_now;
        QueryPerformanceCounter(&time_render_now);
        state.platform_state.timing.frame_rate_raw = 1.0 / ((f64)(time_render_now - time_last) / (f64)perf_freq);
      }

      /******************************/
      /* Frame Rate Limiting        */
      /******************************/
      if (state.platform_state.timing.frame_rate_target > 0)
      {
        i64 time_now;
        i64 remaining_ticks;

        f64 target_frame_time = (f64)perf_freq / (f64)state.platform_state.timing.frame_rate_target;
        i64 target_ticks = (i64)target_frame_time;

        time_start_fps_cap += target_ticks;

        QueryPerformanceCounter(&time_now);

        remaining_ticks = time_start_fps_cap - time_now;

        if (remaining_ticks > 0)
        {
          i64 spin_ticks;

          spin_ticks = (i64)((f64)perf_freq * 0.0015);

          if (remaining_ticks > spin_ticks)
          {
            u32 sleep_ms;

            sleep_ms = (u32)((f64)(remaining_ticks - spin_ticks) * 1000.0 / (f64)perf_freq);

            if (sleep_ms > 0)
            {
              Sleep(sleep_ms);
            }
          }

          for (;;)
          {
            QueryPerformanceCounter(&time_now);

            if (time_now >= time_start_fps_cap)
            {
              break;
            }
          }
        }
        else
        {
          QueryPerformanceCounter(&time_now);

          if (time_now - time_start_fps_cap > target_ticks)
          {
            time_start_fps_cap = time_now;
          }
        }
      }

      state.platform_state.timing.frame_count++;
    }
  }

  return 0;
}

/* #############################################################################
 * # [SECTION] nostdlib entry point
 * #############################################################################
 */
#ifdef __clang__
#elif __GNUC__
__attribute((externally_visible))
#endif
i32 WinMainCRTStartup(void)
{
  u8 *cmdline = (u8 *)GetCommandLineA();
  u8 *argv[9];
  i32 argc = 0;

  i32 return_code;

  /* Parse command line arguments into argv */
  while (*cmdline)
  {
    /* skip whitespace */
    while (*cmdline == ' ' || *cmdline == '\t')
    {
      cmdline++;
    }

    if (!*cmdline)
    {
      break;
    }

    if (argc < 8)
    {
      argv[argc++] = cmdline;
    }

    /* parse token (basic, no quote handling) */
    while (*cmdline && *cmdline != ' ' && *cmdline != '\t')
    {
      cmdline++;
    }

    if (*cmdline)
    {
      *cmdline++ = '\0';
    }
  }

  argv[argc] = (u8 *)0;

  /* Run the program and exit with return code */
  return_code = win32_start(argc, argv);
  ExitProcess((u32)return_code);
  return return_code;
}

/*
   ------------------------------------------------------------------------------
   This software is available under 2 licenses -- choose whichever you prefer.
   ------------------------------------------------------------------------------
   ALTERNATIVE A - MIT License
   Copyright (c) 2026 nickscha
   Permission is hereby granted, free of charge, to any person obtaining a copy of
   this software and associated documentation files (the "Software"), to deal in
   the Software without restriction, including without limitation the rights to
   use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
   of the Software, and to permit persons to whom the Software is furnished to do
   so, subject to the following conditions:
   The above copyright notice and this permission notice shall be included in all
   copies or substantial portions of the Software.
   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
   SOFTWARE.
   ------------------------------------------------------------------------------
   ALTERNATIVE B - Public Domain (www.unlicense.org)
   This is free and unencumbered software released into the public domain.
   Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
   software, either in source code form or as a compiled binary, for any purpose,
   commercial or non-commercial, and by any means.
   In jurisdictions that recognize copyright laws, the author or authors of this
   software dedicate any and all copyright interest in the software to the public
   domain. We make this dedication for the benefit of the public at large and to
   the detriment of our heirs and successors. We intend this dedication to be an
   overt act of relinquishment in perpetuity of all present and future rights to
   this software under copyright law.
   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
   ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
   WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
   ------------------------------------------------------------------------------
*/