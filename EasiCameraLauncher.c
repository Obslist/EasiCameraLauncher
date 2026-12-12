#define UNICODE
#define _UNICODE

#include <windows.h>
#include <commdlg.h>
#include <tlhelp32.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#ifndef PROCESS_QUERY_LIMITED_INFORMATION
#define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
#endif
#ifndef COINIT_APARTMENTTHREADED
#define COINIT_APARTMENTTHREADED 0x2
#endif
#ifndef CLSCTX_INPROC_SERVER
#define CLSCTX_INPROC_SERVER 1
#endif
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif

#define TIMER_FRAME 1
#define TIMER_POLL 2
#define TIMER_DEADLINE 3
#define FRAME_MS 16
#define POLL_MS 200
#define DEADLINE_MS 60000
#define PROC_WAIT_MS 3000
#define FADE_FRAMES 8
#define PIDCACHE_MAX 24

#define CARD_W 460
#define CARD_H 180
#define MARGIN 24
#define RADIUS 12
#define ICON_SIZE 72
#define ICON_X 28
#define ICON_Y 26
#define TEXT_X 118
#define TEXT_SIZE 30

#define PIXFMT_PARGB 0x000E200B

#define APP_TITLE L"希沃视频展台"
#define PHOTO_NAME L"photo.png"
#define SHORTCUT_NAME L"希沃视频展台（快速启动）.lnk"
#define CONFIG_NAME L"EasiCameraLauncher.ini"
#define MUTEX_NAME L"Local\\EasiCameraLauncher_SingleInstance"
#define PATHMAX (MAX_PATH * 2)

#define CSIDL_DESKTOP 0x10
#define CSIDL_COMMON_DESKTOP 0x19

typedef BOOL (WINAPI *PFN_GetOpenFileNameW)(OPENFILENAMEW *);
typedef HINSTANCE (WINAPI *PFN_ShellExecuteW)(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT);
typedef HRESULT (WINAPI *PFN_SHGetFolderPathW)(HWND, int, HANDLE, DWORD, LPWSTR);
typedef HRESULT (WINAPI *PFN_CoInitializeEx)(void *, DWORD);
typedef void (WINAPI *PFN_CoUninitialize)(void);
typedef HRESULT (WINAPI *PFN_CoCreateInstance)(const GUID *, void *, DWORD, const GUID *, void **);

typedef struct {
    UINT32 GdiplusVersion;
    void *DebugEventCallback;
    BOOL SuppressBackgroundThread;
    BOOL SuppressExternalCodecs;
} GdiplusStartupInput;

typedef struct {
    INT X;
    INT Y;
    INT Width;
    INT Height;
} GpRect;

typedef struct {
    UINT32 Width;
    UINT32 Height;
    INT32 Stride;
    INT32 PixelFormat;
    void *Scan0;
    unsigned long long Reserved;
} GdiBitmapData;

typedef int (*PFN_GdiplusStartup)(unsigned long long *token, const GdiplusStartupInput *input, void *output);
typedef void (*PFN_GdiplusShutdown)(unsigned long long token);
typedef int (*PFN_GdipCreateBitmapFromFile)(const wchar_t *filename, void **bitmap);
typedef int (*PFN_GdipCreateBitmapFromScan0)(int width, int height, int stride, int format, unsigned char *scan0, void **bitmap);
typedef int (*PFN_GdipGetImageWidth)(void *image, UINT *width);
typedef int (*PFN_GdipGetImageHeight)(void *image, UINT *height);
typedef int (*PFN_GdipGetImageGraphicsContext)(void *image, void **graphics);
typedef int (*PFN_GdipSetInterpolationMode)(void *graphics, int mode);
typedef int (*PFN_GdipSetPixelOffsetMode)(void *graphics, int mode);
typedef int (*PFN_GdipDrawImageRectI)(void *graphics, void *image, int x, int y, int w, int h);
typedef int (*PFN_GdipDeleteGraphics)(void *graphics);
typedef int (*PFN_GdipDisposeImage)(void *image);
typedef int (*PFN_GdipBitmapLockBits)(void *bitmap, const GpRect *rect, UINT flags, int format, GdiBitmapData *locked);
typedef int (*PFN_GdipBitmapUnlockBits)(void *bitmap, GdiBitmapData *locked);
typedef int (*PFN_GdipGraphicsClear)(void *graphics, unsigned int color);
typedef int (*PFN_GdipBitmapGetPixel)(void *bitmap, int x, int y, unsigned int *color);

typedef struct {
    PFN_GdiplusStartup startup;
    PFN_GdiplusShutdown shutdown;
    PFN_GdipCreateBitmapFromFile createFromFile;
    PFN_GdipCreateBitmapFromScan0 createFromScan0;
    PFN_GdipGetImageWidth getWidth;
    PFN_GdipGetImageHeight getHeight;
    PFN_GdipGetImageGraphicsContext getGfx;
    PFN_GdipSetInterpolationMode setInterp;
    PFN_GdipSetPixelOffsetMode setOffset;
    PFN_GdipDrawImageRectI drawRect;
    PFN_GdipDeleteGraphics delGfx;
    PFN_GdipDisposeImage disposeImage;
    PFN_GdipBitmapLockBits lockBits;
    PFN_GdipBitmapUnlockBits unlockBits;
    PFN_GdipGraphicsClear clearGfx;
    PFN_GdipBitmapGetPixel getPixel;
} GdiplusFns;

int WINAPI MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar);
int WINAPI WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR lpDefaultChar, LPBOOL lpUsedDefaultChar);
ULONGLONG WINAPI GetTickCount64(void);
BOOL WINAPI QueryFullProcessImageNameW(HANDLE hProcess, DWORD dwFlags, LPWSTR lpExeName, PDWORD lpdwSize);
BOOL WINAPI SetProcessDpiAwarenessContext(void *value);
UINT WINAPI GetDpiForWindow(HWND hwnd);

typedef struct IShellLinkW IShellLinkW;
typedef struct IPersistFile IPersistFile;

typedef struct IShellLinkWVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(IShellLinkW *This, const GUID *riid, void **ppv);
    ULONG (STDMETHODCALLTYPE *AddRef)(IShellLinkW *This);
    ULONG (STDMETHODCALLTYPE *Release)(IShellLinkW *This);
    HRESULT (STDMETHODCALLTYPE *GetPath)(IShellLinkW *This, LPWSTR pszFile, int cch, void *pfd, DWORD fFlags);
    HRESULT (STDMETHODCALLTYPE *GetIDList)(IShellLinkW *This, void **ppidl);
    HRESULT (STDMETHODCALLTYPE *SetIDList)(IShellLinkW *This, void *pidl);
    HRESULT (STDMETHODCALLTYPE *GetDescription)(IShellLinkW *This, LPWSTR pszName, int cch);
    HRESULT (STDMETHODCALLTYPE *SetDescription)(IShellLinkW *This, LPCWSTR pszName);
    HRESULT (STDMETHODCALLTYPE *GetWorkingDirectory)(IShellLinkW *This, LPWSTR pszDir, int cch);
    HRESULT (STDMETHODCALLTYPE *SetWorkingDirectory)(IShellLinkW *This, LPCWSTR pszDir);
    HRESULT (STDMETHODCALLTYPE *GetArguments)(IShellLinkW *This, LPWSTR pszArgs, int cch);
    HRESULT (STDMETHODCALLTYPE *SetArguments)(IShellLinkW *This, LPCWSTR pszArgs);
    HRESULT (STDMETHODCALLTYPE *GetHotkey)(IShellLinkW *This, WORD *pwHotkey);
    HRESULT (STDMETHODCALLTYPE *SetHotkey)(IShellLinkW *This, WORD wHotkey);
    HRESULT (STDMETHODCALLTYPE *GetShowCmd)(IShellLinkW *This, int *piShowCmd);
    HRESULT (STDMETHODCALLTYPE *SetShowCmd)(IShellLinkW *This, int iShowCmd);
    HRESULT (STDMETHODCALLTYPE *GetIconLocation)(IShellLinkW *This, LPWSTR pszIconPath, int cch, int *piIcon);
    HRESULT (STDMETHODCALLTYPE *SetIconLocation)(IShellLinkW *This, LPCWSTR pszIconPath, int iIcon);
    HRESULT (STDMETHODCALLTYPE *SetRelativePath)(IShellLinkW *This, LPCWSTR pszPathRel, DWORD dwReserved);
    HRESULT (STDMETHODCALLTYPE *Resolve)(IShellLinkW *This, HWND hwnd, DWORD fFlags);
    HRESULT (STDMETHODCALLTYPE *SetPath)(IShellLinkW *This, LPCWSTR pszFile);
} IShellLinkWVtbl;

struct IShellLinkW {
    IShellLinkWVtbl *lpVtbl;
};

typedef struct IPersistFileVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(IPersistFile *This, const GUID *riid, void **ppv);
    ULONG (STDMETHODCALLTYPE *AddRef)(IPersistFile *This);
    ULONG (STDMETHODCALLTYPE *Release)(IPersistFile *This);
    HRESULT (STDMETHODCALLTYPE *GetClassID)(IPersistFile *This, GUID *pClassID);
    HRESULT (STDMETHODCALLTYPE *IsDirty)(IPersistFile *This);
    HRESULT (STDMETHODCALLTYPE *Load)(IPersistFile *This, const wchar_t *pszFileName, DWORD dwMode);
    HRESULT (STDMETHODCALLTYPE *Save)(IPersistFile *This, const wchar_t *pszFileName, BOOL fRemember);
    HRESULT (STDMETHODCALLTYPE *SaveCompleted)(IPersistFile *This, const wchar_t *pszFileName);
    HRESULT (STDMETHODCALLTYPE *GetCurFile)(IPersistFile *This, wchar_t **ppszFileName);
} IPersistFileVtbl;

struct IPersistFile {
    IPersistFileVtbl *lpVtbl;
};

static const GUID CLSID_ShellLink = {0x00021401, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID IID_IShellLinkW = {0x000214F9, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID IID_IPersistFile = {0x0000010B, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

static HINSTANCE g_inst;
static HWND g_wnd;
static HDC g_dc;
static HBITMAP g_bmp;
static unsigned char *g_bits;
static unsigned char *g_static;
static int g_w;
static int g_h;
static int g_x;
static int g_y;
static int g_scale = 100;
static int g_cardW;
static int g_cardH;
static int g_frame;
static int g_started;
static int g_usePhoto;
static unsigned long long g_startTick;
static unsigned long long g_procTick;
typedef struct {
    DWORD pid;
    int isCam;
    int titleOk;
} PidCacheEntry;

static HWND g_found;
static PidCacheEntry g_pidCache[PIDCACHE_MAX];
static int g_pidCacheCount;
static HMODULE g_gpMod;
static unsigned long long g_gpToken;
static void *g_gpImage;
static unsigned char *g_photoBuf;
static GdiplusFns g_gp;
static wchar_t g_launcher[PATHMAX];
static wchar_t g_camRoot[PATHMAX];
static wchar_t g_exePath[PATHMAX];
static wchar_t g_exeDir[PATHMAX];

static int S(int v)
{
    return (v * g_scale + 50) / 100;
}

static int FileExists(const wchar_t *path)
{
    DWORD attr = GetFileAttributesW(path);
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

static void JoinPath(wchar_t *out, const wchar_t *a, const wchar_t *b)
{
    wcscpy(out, a);
    wcscat(out, L"\\");
    wcscat(out, b);
}

static const wchar_t *BaseName(const wchar_t *p)
{
    const wchar_t *s = wcsrchr(p, L'\\');
    return s ? s + 1 : p;
}

static int PathUnder(const wchar_t *path, const wchar_t *root)
{
    int i = 0;
    if (root[0] == 0) return 0;
    while (root[i]) {
        wchar_t a = path[i];
        wchar_t b = root[i];
        if (a >= L'A' && a <= L'Z') a = (wchar_t)(a - L'A' + L'a');
        if (b >= L'A' && b <= L'Z') b = (wchar_t)(b - L'A' + L'a');
        if (a != b) return 0;
        i++;
    }
    return path[i] == L'\\' || path[i] == 0;
}

static void ComputeCamRoot(void)
{
    wchar_t *p;
    g_camRoot[0] = 0;
    if (g_launcher[0] == 0) return;
    wcscpy(g_camRoot, g_launcher);
    p = wcsrchr(g_camRoot, L'\\');
    if (p) *p = 0;
    p = wcsrchr(g_camRoot, L'\\');
    if (p && _wcsicmp(p + 1, L"sweclauncher") == 0) *p = 0;
}

static void BuildConfigPath(wchar_t *out, int local)
{
    wchar_t base[PATHMAX];
    DWORD n;
    out[0] = 0;
    if (local) {
        n = GetEnvironmentVariableW(L"LOCALAPPDATA", base, PATHMAX);
        if (n == 0 || n >= PATHMAX) return;
        wcscpy(out, base);
        wcscat(out, L"\\EasiCameraLauncher");
    } else {
        wcscpy(out, g_exeDir);
    }
    wcscat(out, L"\\");
    wcscat(out, CONFIG_NAME);
}

static int ReadConfigFile(const wchar_t *path, wchar_t *out, int cch)
{
    HANDLE h;
    char buf[8192];
    DWORD rd = 0;
    int len = 0;
    int skip = 0;
    if (!FileExists(path)) return 0;
    h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    if (!ReadFile(h, buf, sizeof(buf) - 2, &rd, NULL)) {
        CloseHandle(h);
        return 0;
    }
    CloseHandle(h);
    buf[rd] = 0;
    buf[rd + 1] = 0;
    if (rd >= 2 && (unsigned char)buf[0] == 0xFF && (unsigned char)buf[1] == 0xFE) {
        len = (int)(rd / 2);
        if (len >= cch) len = cch - 1;
        memcpy(out, buf + 2, (size_t)len * 2);
        out[len] = 0;
    } else {
        if (rd >= 3 && (unsigned char)buf[0] == 0xEF && (unsigned char)buf[1] == 0xBB && (unsigned char)buf[2] == 0xBF) skip = 3;
        len = MultiByteToWideChar(CP_UTF8, 0, buf + skip, (int)rd - skip, out, cch - 1);
        if (len <= 0) return 0;
        out[len] = 0;
    }
    while (len > 0 && (out[len - 1] == L'\r' || out[len - 1] == L'\n' || out[len - 1] == L' ' || out[len - 1] == L'\t')) out[--len] = 0;
    return len > 0;
}

static int WriteConfigFile(const wchar_t *path, const wchar_t *value)
{
    HANDLE h;
    char *buf;
    int n;
    DWORD wr = 0;
    h = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    n = WideCharToMultiByte(CP_UTF8, 0, value, -1, NULL, 0, NULL, NULL);
    if (n <= 0) {
        CloseHandle(h);
        return 0;
    }
    buf = (char *)malloc((size_t)n + 1);
    if (!buf) {
        CloseHandle(h);
        return 0;
    }
    WideCharToMultiByte(CP_UTF8, 0, value, -1, buf, n, NULL, NULL);
    WriteFile(h, buf, (DWORD)(n - 1), &wr, NULL);
    CloseHandle(h);
    free(buf);
    return 1;
}

static void SaveConfig(const wchar_t *launcher)
{
    wchar_t path[PATHMAX];
    wchar_t dir[PATHMAX];
    wchar_t *p;
    BuildConfigPath(path, 0);
    if (WriteConfigFile(path, launcher)) return;
    BuildConfigPath(path, 1);
    if (path[0] == 0) return;
    wcscpy(dir, path);
    p = wcsrchr(dir, L'\\');
    if (p) {
        *p = 0;
        CreateDirectoryW(dir, NULL);
    }
    WriteConfigFile(path, launcher);
}

static int LoadConfig(wchar_t *out, int cch)
{
    wchar_t path[PATHMAX];
    BuildConfigPath(path, 0);
    if (ReadConfigFile(path, out, cch) && FileExists(out)) return 1;
    BuildConfigPath(path, 1);
    if (ReadConfigFile(path, out, cch) && FileExists(out)) return 1;
    out[0] = 0;
    return 0;
}

static int FindDefaultLauncher(wchar_t *out, int cch)
{
    static const wchar_t *envs[2] = {L"ProgramFiles(x86)", L"ProgramFiles"};
    int i;
    (void)cch;
    for (i = 0; i < 2; i++) {
        wchar_t root[PATHMAX];
        wchar_t p[PATHMAX];
        if (!GetEnvironmentVariableW(envs[i], root, PATHMAX)) continue;
        wcscpy(p, root);
        wcscat(p, L"\\Seewo\\EasiCamera\\sweclauncher\\sweclauncher.exe");
        if (FileExists(p)) {
            wcscpy(out, p);
            return 1;
        }
    }
    for (i = 0; i < 2; i++) {
        wchar_t root[PATHMAX];
        wchar_t pattern[PATHMAX];
        wchar_t p[PATHMAX];
        WIN32_FIND_DATAW fd;
        HANDLE h;
        if (!GetEnvironmentVariableW(envs[i], root, PATHMAX)) continue;
        wcscpy(pattern, root);
        wcscat(pattern, L"\\Seewo\\EasiCamera*");
        h = FindFirstFileW(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            wcscpy(p, root);
            wcscat(p, L"\\Seewo\\");
            wcscat(p, fd.cFileName);
            wcscat(p, L"\\sweclauncher\\sweclauncher.exe");
            if (FileExists(p)) {
                FindClose(h);
                wcscpy(out, p);
                return 1;
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return 0;
}

static int PickLauncher(wchar_t *out, int cch)
{
    HMODULE mod;
    PFN_GetOpenFileNameW fn;
    OPENFILENAMEW ofn;
    wchar_t buf[PATHMAX];
    int ok = 0;
    mod = LoadLibraryW(L"comdlg32.dll");
    if (!mod) return 0;
    fn = (PFN_GetOpenFileNameW)GetProcAddress(mod, "GetOpenFileNameW");
    if (!fn) {
        FreeLibrary(mod);
        return 0;
    }
    buf[0] = 0;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = L"展台启动器 (sweclauncher.exe)\0sweclauncher.exe\0所有程序 (*.exe)\0*.exe\0\0";
    ofn.lpstrFile = buf;
    ofn.nMaxFile = PATHMAX;
    ofn.lpstrTitle = L"选择希沃视频展台启动器";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER | OFN_HIDEREADONLY;
    if (fn(&ofn) && buf[0] && (int)wcslen(buf) < cch) {
        wcscpy(out, buf);
        ok = 1;
    }
    FreeLibrary(mod);
    return ok;
}

static int GetDesktopPath(int common, wchar_t *out)
{
    HMODULE sh;
    PFN_SHGetFolderPathW fn;
    out[0] = 0;
    sh = LoadLibraryW(L"shell32.dll");
    if (sh) {
        fn = (PFN_SHGetFolderPathW)GetProcAddress(sh, "SHGetFolderPathW");
        if (fn && SUCCEEDED(fn(NULL, common ? CSIDL_COMMON_DESKTOP : CSIDL_DESKTOP, NULL, 0, out)) && out[0]) {
            FreeLibrary(sh);
            return 1;
        }
        FreeLibrary(sh);
    }
    out[0] = 0;
    if (common) {
        if (!GetEnvironmentVariableW(L"PUBLIC", out, PATHMAX)) return 0;
    } else {
        if (!GetEnvironmentVariableW(L"USERPROFILE", out, PATHMAX)) return 0;
    }
    wcscat(out, L"\\Desktop");
    return 1;
}

static int SaveShortcut(const wchar_t *lnkPath, PFN_CoCreateInstance fnCreate)
{
    IShellLinkW *link = NULL;
    IPersistFile *pf = NULL;
    HRESULT hr;
    int ok = 0;
    hr = fnCreate(&CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&link);
    if (FAILED(hr) || !link) return 0;
    link->lpVtbl->SetPath(link, g_exePath);
    link->lpVtbl->SetWorkingDirectory(link, g_exeDir);
    link->lpVtbl->SetDescription(link, L"希沃视频展台（带启动提示）");
    if (g_launcher[0]) link->lpVtbl->SetIconLocation(link, g_launcher, 0);
    hr = link->lpVtbl->QueryInterface(link, &IID_IPersistFile, (void **)&pf);
    if (SUCCEEDED(hr) && pf) {
        if (SUCCEEDED(pf->lpVtbl->Save(pf, lnkPath, TRUE))) ok = 1;
        pf->lpVtbl->Release(pf);
    }
    link->lpVtbl->Release(link);
    return ok;
}

static int CreateDesktopShortcut(wchar_t *created, int cch)
{
    HMODULE ole;
    PFN_CoInitializeEx fnInit;
    PFN_CoUninitialize fnUninit;
    PFN_CoCreateInstance fnCreate;
    wchar_t desk[PATHMAX];
    wchar_t lnk[PATHMAX];
    int i;
    int ok = 0;
    created[0] = 0;
    ole = LoadLibraryW(L"ole32.dll");
    if (!ole) return 0;
    fnInit = (PFN_CoInitializeEx)GetProcAddress(ole, "CoInitializeEx");
    fnUninit = (PFN_CoUninitialize)GetProcAddress(ole, "CoUninitialize");
    fnCreate = (PFN_CoCreateInstance)GetProcAddress(ole, "CoCreateInstance");
    if (!fnInit || !fnUninit || !fnCreate) {
        FreeLibrary(ole);
        return 0;
    }
    fnInit(NULL, COINIT_APARTMENTTHREADED);
    for (i = 0; i < 2 && !ok; i++) {
        if (!GetDesktopPath(i == 0, desk)) continue;
        JoinPath(lnk, desk, SHORTCUT_NAME);
        if (SaveShortcut(lnk, fnCreate)) {
            ok = 1;
            if ((int)wcslen(lnk) < cch) wcscpy(created, lnk);
        }
    }
    fnUninit();
    FreeLibrary(ole);
    return ok;
}

static void ReportShortcut(int ok, const wchar_t *path)
{
    wchar_t msg[PATHMAX + 256];
    if (ok) {
        wcscpy(msg, L"已在桌面生成快捷方式：\n\n");
        wcscat(msg, path);
    } else {
        wcscpy(msg, L"生成桌面快捷方式失败。");
    }
    MessageBoxW(NULL, msg, APP_TITLE, MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
}

static int RunInit(void)
{
    wchar_t path[PATHMAX];
    wchar_t msg[PATHMAX + 256];
    wchar_t created[PATHMAX];
    int r;
    if (FindDefaultLauncher(path, PATHMAX)) {
        wcscpy(g_launcher, path);
        SaveConfig(g_launcher);
        wcscpy(msg, L"已找到希沃视频展台启动器：\n\n");
        wcscat(msg, g_launcher);
        wcscat(msg, L"\n\n是否立即在桌面生成快捷方式？");
        r = MessageBoxW(NULL, msg, APP_TITLE, MB_YESNO | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
        if (r == IDYES) ReportShortcut(CreateDesktopShortcut(created, PATHMAX), created);
        return 1;
    }
    MessageBoxW(NULL,
                L"未在默认安装路径找到希沃视频展台启动器。\n\n请在接下来的窗口中手动选择展台启动器（通常为 sweclauncher.exe）。",
                APP_TITLE, MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
    if (!PickLauncher(path, PATHMAX)) return 0;
    wcscpy(g_launcher, path);
    SaveConfig(g_launcher);
    wcscpy(msg, L"已设置展台启动器：\n\n");
    wcscat(msg, g_launcher);
    wcscat(msg, L"\n\n是否立即在桌面生成快捷方式？");
    r = MessageBoxW(NULL, msg, APP_TITLE, MB_YESNO | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
    if (r == IDYES) ReportShortcut(CreateDesktopShortcut(created, PATHMAX), created);
    return 1;
}

static int GetProcessImage(DWORD pid, wchar_t *out, int cch)
{
    HANDLE h;
    DWORD sz = (DWORD)cch;
    int ok = 0;
    out[0] = 0;
    h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return 0;
    if (QueryFullProcessImageNameW(h, 0, out, &sz)) ok = 1;
    CloseHandle(h);
    return ok;
}

static void ResetPidCache(void)
{
    g_pidCacheCount = 0;
}

static int LookupPid(DWORD pid, int *isCam, int *titleOk)
{
    int i;
    wchar_t img[PATHMAX];
    for (i = 0; i < g_pidCacheCount; i++) {
        if (g_pidCache[i].pid == pid) {
            *isCam = g_pidCache[i].isCam;
            *titleOk = g_pidCache[i].titleOk;
            return 1;
        }
    }
    *isCam = 0;
    *titleOk = 0;
    if (GetProcessImage(pid, img, PATHMAX)) {
        const wchar_t *base = BaseName(img);
        *isCam = (_wcsicmp(base, L"EasiCamera.exe") == 0);
        *titleOk = (_wcsicmp(base, L"sweclauncher.exe") != 0 && PathUnder(img, g_camRoot));
    }
    if (g_pidCacheCount < PIDCACHE_MAX) {
        g_pidCache[g_pidCacheCount].pid = pid;
        g_pidCache[g_pidCacheCount].isCam = *isCam;
        g_pidCache[g_pidCacheCount].titleOk = *titleOk;
        g_pidCacheCount++;
    }
    return 1;
}

static BOOL CALLBACK EnumProc(HWND hwnd, LPARAM lp)
{
    wchar_t title[512];
    DWORD pid = 0;
    int len;
    int nameMatch;
    int titleOk;
    int titleMatch;
    LONG ex;
    RECT rc;
    (void)lp;
    if (hwnd == g_wnd) return TRUE;
    if (!IsWindowVisible(hwnd)) return TRUE;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) return TRUE;
    len = GetWindowTextW(hwnd, title, 511);
    if (len < 0) len = 0;
    title[len] = 0;
    LookupPid(pid, &nameMatch, &titleOk);
    titleMatch = (len > 0 && wcsstr(title, APP_TITLE) != NULL && titleOk);
    if (!nameMatch && !titleMatch) return TRUE;
    ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return TRUE;
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    if (!IsIconic(hwnd) && (rc.right - rc.left < 200 || rc.bottom - rc.top < 150)) return TRUE;
    g_found = hwnd;
    return FALSE;
}

static HWND FindCameraWindow(void)
{
    g_found = NULL;
    ResetPidCache();
    EnumWindows(EnumProc, 0);
    return g_found;
}

static int IsCameraProcessRunning(void)
{
    HANDLE snap;
    PROCESSENTRY32W pe;
    int found = 0;
    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, L"EasiCamera.exe") == 0) {
                found = 1;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

static void RaiseWindow(HWND hwnd)
{
    DWORD fgPid = 0;
    DWORD fgTid;
    DWORD myTid;
    if (IsIconic(hwnd)) ShowWindow(hwnd, SW_RESTORE);
    else ShowWindow(hwnd, SW_SHOW);
    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);
    if (GetForegroundWindow() == hwnd) return;
    fgTid = GetWindowThreadProcessId(GetForegroundWindow(), &fgPid);
    myTid = GetCurrentThreadId();
    if (fgTid && fgTid != myTid) {
        AttachThreadInput(myTid, fgTid, TRUE);
        BringWindowToTop(hwnd);
        SetForegroundWindow(hwnd);
        AttachThreadInput(myTid, fgTid, FALSE);
    }
}

static int StartLauncher(void)
{
    wchar_t dir[PATHMAX];
    wchar_t *p;
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    HMODULE sh;
    PFN_ShellExecuteW fn;
    int r = 0;
    wcscpy(dir, g_launcher);
    p = wcsrchr(dir, L'\\');
    if (p) *p = 0;
    p = wcsrchr(dir, L'\\');
    if (p && _wcsicmp(p + 1, L"sweclauncher") == 0) *p = 0;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNORMAL;
    ZeroMemory(&pi, sizeof(pi));
    if (CreateProcessW(g_launcher, NULL, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        if (pi.hProcess) CloseHandle(pi.hProcess);
        if (pi.hThread) CloseHandle(pi.hThread);
        return 1;
    }
    sh = LoadLibraryW(L"shell32.dll");
    if (!sh) return 0;
    fn = (PFN_ShellExecuteW)GetProcAddress(sh, "ShellExecuteW");
    if (fn) r = ((INT_PTR)fn(NULL, L"open", g_launcher, NULL, dir, SW_SHOWNORMAL) > 32);
    FreeLibrary(sh);
    return r;
}

static void RequestQuit(void)
{
    HWND w = g_wnd;
    if (!w) return;
    g_wnd = NULL;
    KillTimer(w, TIMER_FRAME);
    KillTimer(w, TIMER_POLL);
    KillTimer(w, TIMER_DEADLINE);
    DestroyWindow(w);
}

static void Poll(void)
{
    HWND target;
    unsigned long long now;
    target = FindCameraWindow();
    if (target) {
        RaiseWindow(target);
        RequestQuit();
        return;
    }
    now = GetTickCount64();
    if (now - g_startTick >= DEADLINE_MS) {
        RequestQuit();
        return;
    }
    if (g_started == 1) return;
    if (g_started == 2) {
        if (now - g_procTick < PROC_WAIT_MS) return;
    } else if (IsCameraProcessRunning()) {
        g_started = 2;
        g_procTick = now;
        return;
    }
    if (StartLauncher()) {
        g_started = 1;
    } else {
        MessageBoxW(NULL, L"无法启动希沃视频展台启动器。", APP_TITLE, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
        RequestQuit();
    }
}

static void Present(void)
{
    POINT src;
    POINT dst;
    SIZE sz;
    BLENDFUNCTION bf;
    src.x = 0;
    src.y = 0;
    dst.x = g_x;
    dst.y = g_y;
    sz.cx = g_w;
    sz.cy = g_h;
    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    UpdateLayeredWindow(g_wnd, NULL, &dst, &sz, g_dc, &src, 0, &bf, ULW_ALPHA);
}

static void GpRelease(void)
{
    if (g_gpImage && g_gp.disposeImage) {
        g_gp.disposeImage(g_gpImage);
        g_gpImage = NULL;
    }
    if (g_gpToken && g_gp.shutdown) {
        g_gp.shutdown(g_gpToken);
        g_gpToken = 0;
    }
    if (g_gpMod) {
        FreeLibrary(g_gpMod);
        g_gpMod = NULL;
    }
    ZeroMemory(&g_gp, sizeof(g_gp));
}

static int LoadPhoto(UINT *pw, UINT *ph)
{
    wchar_t path[PATHMAX];
    GdiplusStartupInput si;
    void *img = NULL;
    *pw = 0;
    *ph = 0;
    g_gpMod = LoadLibraryW(L"gdiplus.dll");
    if (!g_gpMod) return 0;
    g_gp.startup = (PFN_GdiplusStartup)GetProcAddress(g_gpMod, "GdiplusStartup");
    g_gp.shutdown = (PFN_GdiplusShutdown)GetProcAddress(g_gpMod, "GdiplusShutdown");
    g_gp.createFromFile = (PFN_GdipCreateBitmapFromFile)GetProcAddress(g_gpMod, "GdipCreateBitmapFromFile");
    g_gp.createFromScan0 = (PFN_GdipCreateBitmapFromScan0)GetProcAddress(g_gpMod, "GdipCreateBitmapFromScan0");
    g_gp.getWidth = (PFN_GdipGetImageWidth)GetProcAddress(g_gpMod, "GdipGetImageWidth");
    g_gp.getHeight = (PFN_GdipGetImageHeight)GetProcAddress(g_gpMod, "GdipGetImageHeight");
    g_gp.getGfx = (PFN_GdipGetImageGraphicsContext)GetProcAddress(g_gpMod, "GdipGetImageGraphicsContext");
    g_gp.setInterp = (PFN_GdipSetInterpolationMode)GetProcAddress(g_gpMod, "GdipSetInterpolationMode");
    g_gp.setOffset = (PFN_GdipSetPixelOffsetMode)GetProcAddress(g_gpMod, "GdipSetPixelOffsetMode");
    g_gp.drawRect = (PFN_GdipDrawImageRectI)GetProcAddress(g_gpMod, "GdipDrawImageRectI");
    g_gp.delGfx = (PFN_GdipDeleteGraphics)GetProcAddress(g_gpMod, "GdipDeleteGraphics");
    g_gp.disposeImage = (PFN_GdipDisposeImage)GetProcAddress(g_gpMod, "GdipDisposeImage");
    g_gp.lockBits = (PFN_GdipBitmapLockBits)GetProcAddress(g_gpMod, "GdipBitmapLockBits");
    g_gp.unlockBits = (PFN_GdipBitmapUnlockBits)GetProcAddress(g_gpMod, "GdipBitmapUnlockBits");
    g_gp.clearGfx = (PFN_GdipGraphicsClear)GetProcAddress(g_gpMod, "GdipGraphicsClear");
    g_gp.getPixel = (PFN_GdipBitmapGetPixel)GetProcAddress(g_gpMod, "GdipBitmapGetPixel");
    if (!g_gp.startup || !g_gp.shutdown || !g_gp.createFromFile || !g_gp.createFromScan0 ||
        !g_gp.getWidth || !g_gp.getHeight || !g_gp.getGfx || !g_gp.setInterp || !g_gp.setOffset ||
        !g_gp.drawRect || !g_gp.delGfx || !g_gp.disposeImage || !g_gp.lockBits || !g_gp.unlockBits ||
        !g_gp.clearGfx || !g_gp.getPixel) {
        GpRelease();
        return 0;
    }
    ZeroMemory(&si, sizeof(si));
    si.GdiplusVersion = 1;
    if (g_gp.startup(&g_gpToken, &si, NULL) != 0) {
        GpRelease();
        return 0;
    }
    wcscpy(path, g_exeDir);
    wcscat(path, L"\\");
    wcscat(path, PHOTO_NAME);
    if (g_gp.createFromFile(path, &img) != 0 || !img) {
        GpRelease();
        return 0;
    }
    g_gp.getWidth(img, pw);
    g_gp.getHeight(img, ph);
    if (*pw == 0 || *ph == 0) {
        g_gp.disposeImage(img);
        GpRelease();
        return 0;
    }
    g_gpImage = img;
    return 1;
}

static void ComposePhotoCard(void)
{
    int mx = S(MARGIN);
    int my = S(MARGIN);
    int cw = g_cardW;
    int ch = g_cardH;
    double r = (double)S(RADIUS);
    double sh = (double)S(MARGIN);
    int x;
    int y;
    for (y = 0; y < g_h; y++) {
        for (x = 0; x < g_w; x++) {
            double cx = x + 0.5 - (mx + cw / 2.0);
            double cy = y + 0.5 - (my + ch / 2.0);
            double qx = fabs(cx) - cw / 2.0 + r;
            double qy = fabs(cy) - ch / 2.0 + r;
            double ax = qx > 0 ? qx : 0;
            double ay = qy > 0 ? qy : 0;
            double mxq = qx > qy ? qx : qy;
            double d = (mxq < 0 ? mxq : 0) + sqrt(ax * ax + ay * ay) - r;
            double cov = 0.5 - d;
            double shadowA = 0;
            unsigned char *p = g_static + ((size_t)y * g_w + x) * 4;
            if (cov < 0) cov = 0;
            if (cov > 1) cov = 1;
            if (d > 0 && d < sh) {
                double t = 1.0 - d / sh;
                shadowA = 0.30 * t * t;
            }
            if (cov > 0) {
                int sx = x - mx;
                int sy = y - my;
                double br = 1.0;
                double a = cov + shadowA * (1.0 - cov);
                if (sx < 0) sx = 0;
                if (sx >= cw) sx = cw - 1;
                if (sy < 0) sy = 0;
                if (sy >= ch) sy = ch - 1;
                {
                    unsigned char *q = g_photoBuf + ((size_t)sy * cw + sx) * 4;
                    double srcA = (double)q[3] / 255.0;
                    int v;
                    if (d <= 0) {
                        double bt = 1.0 - fabs(d + 0.5);
                        if (bt > 0) br = 1.0 - 0.10 * bt;
                    }
                    a = srcA * cov + shadowA * (1.0 - cov);
                    v = (int)((double)q[0] * cov * br + 0.5);
                    if (v < 0) v = 0;
                    if (v > 255) v = 255;
                    p[0] = (unsigned char)v;
                    v = (int)((double)q[1] * cov * br + 0.5);
                    if (v < 0) v = 0;
                    if (v > 255) v = 255;
                    p[1] = (unsigned char)v;
                    v = (int)((double)q[2] * cov * br + 0.5);
                    if (v < 0) v = 0;
                    if (v > 255) v = 255;
                    p[2] = (unsigned char)v;
                    v = (int)(a * 255.0 + 0.5);
                    if (v < 0) v = 0;
                    if (v > 255) v = 255;
                    p[3] = (unsigned char)v;
                }
            } else if (shadowA > 0) {
                int v = (int)(shadowA * 255.0 + 0.5);
                if (v > 255) v = 255;
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p[3] = (unsigned char)v;
            } else {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
            }
        }
    }
}

static int PaintPhotoCard(UINT iw, UINT ih)
{
    int cw = g_cardW;
    int ch = g_cardH;
    void *dst = NULL;
    void *gfx = NULL;
    GdiBitmapData bd;
    GpRect rc;
    int y;
    unsigned int bg = 0xFF202020u;
    if (!g_gpImage || iw == 0 || ih == 0) return 0;
    {
        unsigned int c = 0;
        if (g_gp.getPixel(g_gpImage, 2, 2, &c) == 0) bg = (0xFF000000u) | (c & 0x00FFFFFFu);
    }
    g_photoBuf = (unsigned char *)malloc((size_t)cw * (size_t)ch * 4);
    if (!g_photoBuf) return 0;
    if (g_gp.createFromScan0(cw, ch, 0, PIXFMT_PARGB, NULL, &dst) != 0 || !dst) {
        free(g_photoBuf);
        g_photoBuf = NULL;
        return 0;
    }
    if (g_gp.getGfx(dst, &gfx) != 0 || !gfx) {
        g_gp.disposeImage(dst);
        free(g_photoBuf);
        g_photoBuf = NULL;
        return 0;
    }
    g_gp.setInterp(gfx, 7);
    g_gp.setOffset(gfx, 2);
    g_gp.clearGfx(gfx, bg);
    g_gp.drawRect(gfx, g_gpImage, 0, 0, cw, ch);
    g_gp.delGfx(gfx);
    rc.X = 0;
    rc.Y = 0;
    rc.Width = cw;
    rc.Height = ch;
    ZeroMemory(&bd, sizeof(bd));
    if (g_gp.lockBits(dst, &rc, 1, PIXFMT_PARGB, &bd) != 0 || !bd.Scan0) {
        g_gp.disposeImage(dst);
        free(g_photoBuf);
        g_photoBuf = NULL;
        return 0;
    }
    for (y = 0; y < ch; y++) {
        memcpy(g_photoBuf + (size_t)y * (size_t)cw * 4, (unsigned char *)bd.Scan0 + (size_t)y * (size_t)bd.Stride, (size_t)cw * 4);
    }
    g_gp.unlockBits(dst, &bd);
    g_gp.disposeImage(dst);
    GpRelease();
    ComposePhotoCard();
    free(g_photoBuf);
    g_photoBuf = NULL;
    return 1;
}

static void BuildStatic(void)
{
    double m = (double)S(MARGIN);
    double cw = (double)g_cardW;
    double ch = (double)g_cardH;
    double r = (double)S(RADIUS);
    double sh = (double)S(MARGIN);
    int x;
    int y;
    for (y = 0; y < g_h; y++) {
        for (x = 0; x < g_w; x++) {
            double cx = x + 0.5 - (m + cw / 2.0);
            double cy = y + 0.5 - (m + ch / 2.0);
            double qx = fabs(cx) - cw / 2.0 + r;
            double qy = fabs(cy) - ch / 2.0 + r;
            double ax = qx > 0 ? qx : 0;
            double ay = qy > 0 ? qy : 0;
            double mx = qx > qy ? qx : qy;
            double d = (mx < 0 ? mx : 0) + sqrt(ax * ax + ay * ay) - r;
            double cov = 0.5 - d;
            double a = 0;
            double rgb;
            unsigned char *p;
            if (cov < 0) cov = 0;
            if (cov > 1) cov = 1;
            if (d > 0 && d < sh) {
                double t = 1.0 - d / sh;
                a = 0.30 * t * t;
            }
            rgb = 255.0 * cov;
            a = cov + a * (1.0 - cov);
            if (d <= 0) {
                double bt = 1.0 - fabs(d + 0.5);
                if (bt > 0) rgb *= (1.0 - 0.10 * bt);
            }
            p = g_static + ((size_t)y * g_w + x) * 4;
            {
                int v = (int)(rgb + 0.5);
                if (v < 0) v = 0;
                if (v > 255) v = 255;
                p[0] = (unsigned char)v;
                p[1] = (unsigned char)v;
                p[2] = (unsigned char)v;
            }
            {
                int v = (int)(a * 255.0 + 0.5);
                if (v < 0) v = 0;
                if (v > 255) v = 255;
                p[3] = (unsigned char)v;
            }
        }
    }
}

static void DrawIconLayer(void)
{
    HICON icon = NULL;
    UINT id = 0;
    int size = S(ICON_SIZE);
    int x0 = S(MARGIN) + S(ICON_X);
    int y0 = S(MARGIN) + S(ICON_Y);
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    HBRUSH br;
    unsigned char *bits = NULL;
    BITMAPINFO bi;
    RECT rc;
    int x;
    int y;
    if (g_launcher[0] == 0) return;
    if (PrivateExtractIconsW(g_launcher, 0, size, size, &icon, &id, 1, 0) == 0 || !icon) return;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    dc = CreateCompatibleDC(NULL);
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    if (bmp && bits) {
        old = SelectObject(dc, bmp);
        rc.left = 0;
        rc.top = 0;
        rc.right = size;
        rc.bottom = size;
        br = CreateSolidBrush(RGB(255, 255, 255));
        FillRect(dc, &rc, br);
        DeleteObject(br);
        DrawIconEx(dc, 0, 0, icon, size, size, 0, NULL, DI_NORMAL);
        for (y = 0; y < size; y++) {
            for (x = 0; x < size; x++) {
                int px = x0 + x;
                int py = y0 + y;
                unsigned char *src;
                unsigned char *dst;
                if (px < 0 || py < 0 || px >= g_w || py >= g_h) continue;
                src = bits + ((size_t)y * size + x) * 4;
                dst = g_static + ((size_t)py * g_w + px) * 4;
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = 255;
            }
        }
        SelectObject(dc, old);
        DeleteObject(bmp);
    }
    DeleteDC(dc);
    DestroyIcon(icon);
}

static void DrawTextLayer(void)
{
    int tw = S(CARD_W - 20 - TEXT_X);
    int th = S(ICON_SIZE);
    int x0 = S(MARGIN) + S(TEXT_X);
    int y0 = S(MARGIN) + S(ICON_Y);
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    HGDIOBJ oldFont;
    HFONT font;
    HBRUSH br;
    unsigned char *bits = NULL;
    BITMAPINFO bi;
    RECT rc;
    int x;
    int y;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = tw;
    bi.bmiHeader.biHeight = -th;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    dc = CreateCompatibleDC(NULL);
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    if (!bmp || !bits) {
        DeleteDC(dc);
        return;
    }
    old = SelectObject(dc, bmp);
    rc.left = 0;
    rc.top = 0;
    rc.right = tw;
    rc.bottom = th;
    br = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(dc, &rc, br);
    DeleteObject(br);
    font = CreateFontW(-S(TEXT_SIZE), 0, 0, 0, 600, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                       DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");
    if (font) {
        oldFont = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        DrawTextW(dc, APP_TITLE, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, oldFont);
        DeleteObject(font);
    }
    for (y = 0; y < th; y++) {
        for (x = 0; x < tw; x++) {
            int px = x0 + x;
            int py = y0 + y;
            int cov;
            unsigned char *src;
            unsigned char *dst;
            if (px < 0 || py < 0 || px >= g_w || py >= g_h) continue;
            src = bits + ((size_t)y * tw + x) * 4;
            cov = src[2];
            if (cov == 0) continue;
            dst = g_static + ((size_t)py * g_w + px) * 4;
            dst[0] = (unsigned char)(255 + (27 - 255) * cov / 255);
            dst[1] = (unsigned char)(255 + (27 - 255) * cov / 255);
            dst[2] = (unsigned char)(255 + (27 - 255) * cov / 255);
        }
    }
    SelectObject(dc, old);
    DeleteObject(bmp);
    DeleteDC(dc);
}

static void RenderFrame(void)
{
    memcpy(g_bits, g_static, (size_t)g_w * (size_t)g_h * 4);
    if (g_frame < FADE_FRAMES) {
        double f = (double)(g_frame + 1) / (double)FADE_FRAMES;
        size_t i;
        size_t n = (size_t)g_w * (size_t)g_h;
        for (i = 0; i < n; i++) {
            unsigned char *p = g_bits + i * 4;
            p[0] = (unsigned char)(p[0] * f);
            p[1] = (unsigned char)(p[1] * f);
            p[2] = (unsigned char)(p[2] * f);
            p[3] = (unsigned char)(p[3] * f);
        }
    }
    Present();
    g_frame++;
}

static int CreateSurface(void)
{
    BITMAPINFO bi;
    HDC screen;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = g_w;
    bi.bmiHeader.biHeight = -g_h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    screen = GetDC(NULL);
    g_dc = CreateCompatibleDC(screen);
    ReleaseDC(NULL, screen);
    if (!g_dc) return 0;
    g_bmp = CreateDIBSection(g_dc, &bi, DIB_RGB_COLORS, (void **)&g_bits, NULL, 0);
    if (!g_bmp || !g_bits) return 0;
    SelectObject(g_dc, g_bmp);
    g_static = (unsigned char *)malloc((size_t)g_w * (size_t)g_h * 4);
    return g_static != NULL;
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_TIMER:
        if (wp == TIMER_FRAME) {
            RenderFrame();
            if (g_frame >= FADE_FRAMES) {
                KillTimer(hwnd, TIMER_FRAME);
                if (g_static) {
                    free(g_static);
                    g_static = NULL;
                }
            }
        } else if (wp == TIMER_POLL) {
            Poll();
        } else if (wp == TIMER_DEADLINE) {
            RequestQuit();
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static int CreateSplash(void)
{
    WNDCLASSEXW wc;
    POINT pt;
    HMONITOR hm;
    MONITORINFO mi;
    UINT dpi;
    UINT iw = 0;
    UINT ih = 0;
    int aw;
    int ah;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_inst;
    wc.lpszClassName = L"EasiCameraLauncherSplash";
    wc.hCursor = LoadCursorW(NULL, IDC_APPSTARTING);
    if (!RegisterClassExW(&wc)) return 0;
    if (!GetCursorPos(&pt)) {
        pt.x = 0;
        pt.y = 0;
    }
    hm = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    ZeroMemory(&mi, sizeof(mi));
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) {
        mi.rcWork.left = 0;
        mi.rcWork.top = 0;
        mi.rcWork.right = GetSystemMetrics(SM_CXSCREEN);
        mi.rcWork.bottom = GetSystemMetrics(SM_CYSCREEN);
    }
    g_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                            wc.lpszClassName, L"", WS_POPUP,
                            mi.rcWork.left, mi.rcWork.top, 10, 10, NULL, NULL, g_inst, NULL);
    if (!g_wnd) return 0;
    dpi = GetDpiForWindow(g_wnd);
    if (dpi == 0) dpi = 96;
    g_scale = (int)((dpi * 100) / 96);
    if (g_scale < 50) g_scale = 50;
    aw = mi.rcWork.right - mi.rcWork.left;
    ah = mi.rcWork.bottom - mi.rcWork.top;
    g_usePhoto = LoadPhoto(&iw, &ih);
    if (g_usePhoto) {
        g_cardW = (int)((double)S(CARD_W) * 1.25 + 0.5);
        g_cardH = (int)((double)g_cardW * (double)ih / (double)iw + 0.5);
    } else {
        g_cardW = S(CARD_W);
        g_cardH = S(CARD_H);
    }
    if (g_cardW < 50) g_cardW = 50;
    if (g_cardH < 50) g_cardH = 50;
    g_w = g_cardW + S(MARGIN) * 2;
    g_h = g_cardH + S(MARGIN) * 2;
    g_x = mi.rcWork.left + (aw - g_w) / 2;
    g_y = mi.rcWork.top + (ah - g_h) / 2;
    if (!CreateSurface()) return 0;
    if (g_usePhoto) {
        if (!PaintPhotoCard(iw, ih)) {
            GpRelease();
            if (g_photoBuf) {
                free(g_photoBuf);
                g_photoBuf = NULL;
            }
            BuildStatic();
            DrawIconLayer();
            DrawTextLayer();
        }
    } else {
        BuildStatic();
        DrawIconLayer();
        DrawTextLayer();
    }
    memcpy(g_bits, g_static, (size_t)g_w * (size_t)g_h * 4);
    SetWindowPos(g_wnd, HWND_TOPMOST, g_x, g_y, g_w, g_h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ShowWindow(g_wnd, SW_SHOWNOACTIVATE);
    g_frame = 0;
    RenderFrame();
    return 1;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrev, LPSTR lpCmdLine, int nCmdShow)
{
    HANDLE mtx;
    MSG msg;
    wchar_t *p;
    (void)hPrev;
    (void)lpCmdLine;
    (void)nCmdShow;
    g_inst = hInstance;
    SetProcessDpiAwarenessContext((void *)-4);
    mtx = CreateMutexW(NULL, TRUE, MUTEX_NAME);
    if (mtx && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mtx);
        return 0;
    }
    GetModuleFileNameW(NULL, g_exePath, PATHMAX);
    wcscpy(g_exeDir, g_exePath);
    p = wcsrchr(g_exeDir, L'\\');
    if (p) *p = 0;
    if (!LoadConfig(g_launcher, PATHMAX)) {
        if (!RunInit()) {
            if (mtx) CloseHandle(mtx);
            return 0;
        }
    }
    ComputeCamRoot();
    g_startTick = GetTickCount64();
    if (!CreateSplash()) {
        if (mtx) CloseHandle(mtx);
        return 1;
    }
    SetTimer(g_wnd, TIMER_FRAME, FRAME_MS, NULL);
    SetTimer(g_wnd, TIMER_POLL, POLL_MS, NULL);
    SetTimer(g_wnd, TIMER_DEADLINE, DEADLINE_MS, NULL);
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_static) free(g_static);
    if (g_bmp) DeleteObject(g_bmp);
    if (g_dc) DeleteDC(g_dc);
    if (mtx) CloseHandle(mtx);
    ExitProcess(0);
    return 0;
}
