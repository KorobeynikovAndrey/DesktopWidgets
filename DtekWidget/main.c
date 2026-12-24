#define UNICODE
#define _UNICODE
#define CINTERFACE
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <unknwn.h>
#include <windowsx.h>
#include "d2d-c.h"
/* DirectWrite ABI declarations for C (Windows SDK dwrite.h is C++). */
typedef struct IDWriteFactory IDWriteFactory;

typedef struct WidgetWriteFactoryVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(IDWriteFactory *, REFIID, void **);
    ULONG (STDMETHODCALLTYPE *AddRef)(IDWriteFactory *);
    ULONG (STDMETHODCALLTYPE *Release)(IDWriteFactory *);
    /* IDWriteFactory methods 3 through 14, unused here. */
    void (STDMETHODCALLTYPE *unused[12])(void);
    HRESULT (STDMETHODCALLTYPE *CreateTextFormat)(IDWriteFactory *, const WCHAR *, void *, int, int, int, FLOAT, const WCHAR *, IDWriteTextFormat **);
} WidgetWriteFactoryVtbl;
struct IDWriteFactory { const WidgetWriteFactoryVtbl *lpVtbl; };

typedef struct WidgetWriteTextFormatVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(IDWriteTextFormat *, REFIID, void **);
    ULONG (STDMETHODCALLTYPE *AddRef)(IDWriteTextFormat *);
    ULONG (STDMETHODCALLTYPE *Release)(IDWriteTextFormat *);
    HRESULT (STDMETHODCALLTYPE *SetTextAlignment)(IDWriteTextFormat *, int);
    HRESULT (STDMETHODCALLTYPE *SetParagraphAlignment)(IDWriteTextFormat *, int);
} WidgetWriteTextFormatVtbl;
struct IDWriteTextFormat { const WidgetWriteTextFormatVtbl *lpVtbl; };

static const GUID widgetWriteFactoryIID = {0xb859ee5a, 0xd838, 0x4b5b, {0xa2,0xe8,0x1a,0xdc,0x7d,0x93,0xdb,0x48}};
HRESULT WINAPI DWriteCreateFactory(int factoryType, REFIID iid, IUnknown **factory);
#define DWRITE_FACTORY_TYPE_SHARED 0
#define DWRITE_FONT_WEIGHT_NORMAL 400
#define DWRITE_FONT_STYLE_NORMAL 0
#define DWRITE_FONT_STRETCH_NORMAL 5
#define DWRITE_TEXT_ALIGNMENT_CENTER 2
#define DWRITE_PARAGRAPH_ALIGNMENT_CENTER 2
#include <winhttp.h>
#include <wincodec.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>

static char GROUP[64];
static int CELL, GAP, HEIGHT, padding, inset, radius, windowRadius, fontSize, markerWidth, pastOpacity, seamOpacity;
#define WIDTH (24 * CELL + 23 * GAP + 2 * padding)
static unsigned colors[4], background, textColor, markerColor;
static WCHAR font[64], skinDir[MAX_PATH], skinIni[MAX_PATH], config[MAX_PATH];
static ID2D1Bitmap *textures[5];
static IWICImagingFactory *wic;
static const WCHAR *textureNames[] = {L"unknown.png", L"on.png", L"off.png", L"maybe.png", L"background.png"};

static int setting(const WCHAR *key, int def)
{
    return GetPrivateProfileIntW(L"Skin", key, def, skinIni);
}
static unsigned rgbSetting(const WCHAR *key, const WCHAR *def)
{
    WCHAR value[32];
    GetPrivateProfileStringW(L"Skin", key, def, value, 32, skinIni);
    return (unsigned)wcstoul(value, NULL, 16);
}
static void loadConfig(void)
{
    WCHAR dir[MAX_PATH], skin[64], group[64];
    GetModuleFileNameW(NULL, dir, MAX_PATH);
    *wcsrchr(dir, L'\\') = 0;
    swprintf_s(config, MAX_PATH, L"%ls\\config.ini", dir);
    GetPrivateProfileStringW(L"General", L"Group", L"GPV8.1", group, 64, config);
    WideCharToMultiByte(CP_UTF8, 0, group, -1, GROUP, sizeof(GROUP), NULL, NULL);
    GetPrivateProfileStringW(L"General", L"Skin", L"Glass", skin, 64, config);
    swprintf_s(skinDir, MAX_PATH, L"%ls\\skins\\%ls", dir, skin);
    swprintf_s(skinIni, MAX_PATH, L"%ls\\skin.ini", skinDir);
    CELL = setting(L"CellWidth", 20); GAP = setting(L"Gap", 2);
    HEIGHT = setting(L"Height", 30); padding = setting(L"Padding", 4);
    inset = setting(L"Inset", 4); radius = setting(L"CellRadius", 3);
    windowRadius = setting(L"WindowRadius", 5); fontSize = setting(L"FontSize", 13);
    markerWidth = setting(L"MarkerWidth", 1); pastOpacity = setting(L"PastOpacity", 60);
    seamOpacity = setting(L"SeamOpacity", 18);
    GetPrivateProfileStringW(L"Skin", L"Font", L"Consolas", font, 64, skinIni);
    colors[0] = rgbSetting(L"Unknown", L"465062"); colors[1] = rgbSetting(L"On", L"63C76B");
    colors[2] = rgbSetting(L"Off", L"FF5E65"); colors[3] = rgbSetting(L"Maybe", L"FFD052");
    background = rgbSetting(L"Background", L"171E2E"); textColor = rgbSetting(L"Text", L"FFDF45");
    markerColor = rgbSetting(L"Marker", L"FFFFFF");
}

static ID2D1Factory *factory;
static IDWriteFactory *writeFactory;
static IDWriteTextFormat *format;
static ID2D1HwndRenderTarget *target;
static ID2D1SolidColorBrush *brush;
static int slots[48];
static HWND window;

static WIDGET_D2D1_COLOR_F color(unsigned rgb)
{
    WIDGET_D2D1_COLOR_F c = {((rgb >> 16) & 255) / 255.0f, ((rgb >> 8) & 255) / 255.0f, (rgb & 255) / 255.0f, 1.0f};
    return c;
}

static void fill(WIDGET_D2D1_RECT_F r, unsigned rgb)
{
    WIDGET_D2D1_COLOR_F c = color(rgb);
    brush->lpVtbl->SetColor(brush, &c);
    target->lpVtbl->FillRectangle(target, &r, (ID2D1Brush *)brush);
}

static void releaseTarget(void)
{
    int i;
    for (i = 0; i < 5; ++i) if (textures[i]) { ((IUnknown *)textures[i])->lpVtbl->Release((IUnknown *)textures[i]); textures[i] = NULL; }
    if (brush) { brush->lpVtbl->Release(brush); brush = NULL; }
    if (target) { target->lpVtbl->Release(target); target = NULL; }
}

static void loadTexture(int i)
{
    WCHAR path[MAX_PATH];
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *converter = NULL;
    BYTE *pixels = NULL;
    WIDGET_D2D1_SIZE_U size;
    WIDGET_BITMAP_PROPERTIES props = {{87, 1}, 96, 96};
    swprintf_s(path, MAX_PATH, L"%ls\\%ls", skinDir, textureNames[i]);
    if (!wic || FAILED(IWICImagingFactory_CreateDecoderFromFilename(wic, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder))) goto done;
    if (FAILED(IWICBitmapDecoder_GetFrame(decoder, 0, &frame))) goto done;
    if (FAILED(IWICImagingFactory_CreateFormatConverter(wic, &converter))) goto done;
    if (FAILED(IWICFormatConverter_Initialize(converter, (IWICBitmapSource *)frame, &GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom))) goto done;
    if (FAILED(IWICFormatConverter_GetSize(converter, &size.width, &size.height))) goto done;
    pixels = HeapAlloc(GetProcessHeap(), 0, size.width * size.height * 4);
    if (!pixels) goto done;
    if (SUCCEEDED(IWICFormatConverter_CopyPixels(converter, NULL, size.width * 4, size.width * size.height * 4, pixels)))
        target->lpVtbl->CreateBitmap(target, size, pixels, size.width * 4, &props, &textures[i]);
done:
    if (pixels) HeapFree(GetProcessHeap(), 0, pixels);
    if (converter) IWICFormatConverter_Release(converter);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
}
static void drawCell(int state, WIDGET_D2D1_ROUNDED_RECT *rr)
{
    WIDGET_D2D1_COLOR_F c = color(colors[state]);
    if (textures[state]) target->lpVtbl->DrawBitmap(target, textures[state], &rr->rect, 1, 1, NULL);
    else {
        brush->lpVtbl->SetColor(brush, &c);
        target->lpVtbl->FillRoundedRectangle(target, rr, (ID2D1Brush *)brush);
    }
}

static HRESULT createTarget(HWND hwnd)
{
    WIDGET_D2D1_RENDER_TARGET_PROPERTIES p = {0};
    WIDGET_D2D1_HWND_RENDER_TARGET_PROPERTIES h = {0};
    WIDGET_D2D1_COLOR_F c = color(0xffffff);
    HRESULT hr;
    if (target) return S_OK;
    p.dpiX = p.dpiY = 96;
    h.hwnd = hwnd;
    h.pixelSize.width = WIDTH;
    h.pixelSize.height = HEIGHT;
    hr = factory->lpVtbl->CreateHwndRenderTarget(factory, &p, &h, &target);
    if (FAILED(hr)) return hr;
    hr = target->lpVtbl->CreateSolidColorBrush(target, &c, NULL, &brush);
    if (FAILED(hr)) releaseTarget();
    else { int i; for (i = 0; i < 5; ++i) loadTexture(i); }
    return hr;
}

static void paint(HWND hwnd)
{
    SYSTEMTIME t;
    WIDGET_D2D1_COLOR_F bg = color(background), text = color(textColor);
    float now;
    int i;
    if (FAILED(createTarget(hwnd))) return;
    GetLocalTime(&t);
    now = padding + (t.wHour + t.wMinute / 60.0f) * (CELL + GAP);
    if (now > WIDTH - padding) now = WIDTH - padding;
    target->lpVtbl->BeginDraw(target);
    target->lpVtbl->Clear(target, &bg);
    if (textures[4]) { WIDGET_D2D1_RECT_F r = {0, 0, WIDTH, HEIGHT}; target->lpVtbl->DrawBitmap(target, textures[4], &r, 1, 1, NULL); }
    for (i = 0; i < 24; ++i) {
        float x = (float)(padding + i * (CELL + GAP));
        WIDGET_D2D1_RECT_F r = {x, inset, x + CELL, HEIGHT - inset};
        WIDGET_D2D1_ROUNDED_RECT rr = {r, radius, radius};
        WCHAR label[3];
        drawCell(slots[i * 2], &rr);
        if (slots[i * 2] != slots[i * 2 + 1]) {
            WIDGET_D2D1_RECT_F clip = {x + CELL / 2, inset, x + CELL, HEIGHT - inset};
            target->lpVtbl->PushAxisAlignedClip(target, &clip, WIDGET_D2D1_ANTIALIAS_MODE_ALIASED);
            drawCell(slots[i * 2 + 1], &rr);
            target->lpVtbl->PopAxisAlignedClip(target);
        }
        { WIDGET_D2D1_RECT_F seam = {x + CELL / 2, inset + 1, x + CELL / 2 + 1, HEIGHT - inset - 1};
          WIDGET_D2D1_COLOR_F shade = {0,0,0,seamOpacity / 100.0f};
          brush->lpVtbl->SetColor(brush, &shade);
          target->lpVtbl->FillRectangle(target, &seam, (ID2D1Brush *)brush); }
        label[0] = L'0' + i / 10; label[1] = L'0' + i % 10; label[2] = 0;
        brush->lpVtbl->SetColor(brush, &text);
        target->lpVtbl->DrawText(target, label, 2, format, &r, (ID2D1Brush *)brush, WIDGET_D2D1_DRAW_TEXT_OPTIONS_NONE, WIDGET_DWRITE_MEASURING_MODE_NATURAL);
    }
    { WIDGET_D2D1_RECT_F past = {padding, inset, now, HEIGHT - inset}; WIDGET_D2D1_COLOR_F shade = {0,0,0,pastOpacity / 100.0f};
      brush->lpVtbl->SetColor(brush, &shade);
      target->lpVtbl->FillRectangle(target, &past, (ID2D1Brush *)brush); }
    { WIDGET_D2D1_RECT_F marker = {now, 1, now + markerWidth, HEIGHT - 1}; fill(marker, markerColor); }
    if (target->lpVtbl->EndDraw(target, NULL, NULL) == D2DERR_RECREATE_TARGET) releaseTarget();
}

static void refresh(void)
{
    HINTERNET session = NULL, connection = NULL, request = NULL;
    char *data = NULL;
    DWORD used = 0, got, status = 0, size = sizeof(status);
    int next[48] = {0}, i;
    char *group, *end, groupKey[68];
    session = WinHttpOpen(L"DtekWidget/1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
    if (!session) goto done;
    WinHttpSetTimeouts(session, 3000, 3000, 5000, 5000);
    connection = WinHttpConnect(session, L"korobeynikovandrey.github.io", INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!connection) goto done;
    request = WinHttpOpenRequest(connection, L"GET", L"/dtek-shutdowns/today.json", NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE | WINHTTP_FLAG_REFRESH);
    if (!request || !WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, NULL, 0, 0, 0) || !WinHttpReceiveResponse(request, NULL)) goto done;
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &status, &size, NULL) || status != 200) goto done;
    data = HeapAlloc(GetProcessHeap(), 0, 262145);
    if (!data) goto done;
    do {
        if (used == 262144 || !WinHttpReadData(request, data + used, 262144 - used, &got)) goto done;
        used += got;
    } while (got);
    data[used] = 0;
    sprintf_s(groupKey, sizeof(groupKey), "\"%s\"", GROUP);
    group = strstr(data, groupKey);
    if (!group || !(group = strchr(group, '{')) || !(end = strchr(group, '}'))) goto done;
    *end = 0;
    for (i = 0; i < 24; ++i) {
        char key[8], *p;
        int a = 0, b = 0;
        sprintf_s(key, sizeof(key), "\"%d\"", i + 1);
        p = strstr(group, key);
        if (!p || !(p = strchr(p, ':')) || !(p = strchr(p, '"'))) goto done;
        ++p;
        if (!strncmp(p, "yes\"", 4)) a = b = 1;
        else if (!strncmp(p, "no\"", 3)) a = b = 2;
        else if (!strncmp(p, "first\"", 6)) { a = 2; b = 1; }
        else if (!strncmp(p, "second\"", 7)) { a = 1; b = 2; }
        else if (!strncmp(p, "maybe\"", 6)) a = b = 3;
        else if (!strncmp(p, "mfirst\"", 7)) { a = 3; b = 1; }
        else if (!strncmp(p, "msecond\"", 8)) { a = 1; b = 3; }
        next[i * 2] = a; next[i * 2 + 1] = b;
    }
    memcpy(slots, next, sizeof(slots));
done:
    if (data) HeapFree(GetProcessHeap(), 0, data);
    if (request) WinHttpCloseHandle(request);
    if (connection) WinHttpCloseHandle(connection);
    if (session) WinHttpCloseHandle(session);
    InvalidateRect(window, NULL, FALSE);
}

static LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_PAINT: { PAINTSTRUCT ps; BeginPaint(hwnd, &ps); paint(hwnd); EndPaint(hwnd, &ps); return 0; }
    case WM_ERASEBKGND: return 1;
    case WM_NCHITTEST: return HTCAPTION;
    case WM_NCRBUTTONUP: DestroyWindow(hwnd); return 0;
    case WM_TIMER: if (w == 2) refresh(); else InvalidateRect(hwnd, NULL, FALSE); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR cmd, int show)
{
    WNDCLASSW wc = {0};
    MSG msg;
    RECT work;
    WIDGET_D2D1_FACTORY_OPTIONS options = {0};
    loadConfig();
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic);
    SetProcessDPIAware();
    if (FAILED(D2D1CreateFactory(WIDGET_D2D1_FACTORY_TYPE_SINGLE_THREADED, &widgetD2DFactoryIID, &options, (void **)&factory))) return 1;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, &widgetWriteFactoryIID, (IUnknown **)&writeFactory))) return 1;
    if (FAILED(writeFactory->lpVtbl->CreateTextFormat(writeFactory, font, NULL, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, (FLOAT)fontSize, L"en-us", &format))) return 1;
    format->lpVtbl->SetTextAlignment(format, DWRITE_TEXT_ALIGNMENT_CENTER);
    format->lpVtbl->SetParagraphAlignment(format, DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    wc.lpfnWndProc = wndproc; wc.hInstance = instance; wc.lpszClassName = L"DtekWidget"; wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, wc.lpszClassName, L"DTEK", WS_POPUP, work.right - WIDTH - 12, work.top + 12, WIDTH, HEIGHT, NULL, NULL, instance, NULL);
    if (!window) return 1;
    SetWindowRgn(window, CreateRoundRectRgn(0, 0, WIDTH + 1, HEIGHT + 1, windowRadius * 2, windowRadius * 2), TRUE);
    ShowWindow(window, SW_SHOWNOACTIVATE);
    SetTimer(window, 1, 30000, NULL);
    SetTimer(window, 2, 300000, NULL);
    refresh();
    while (GetMessageW(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    releaseTarget();
    format->lpVtbl->Release(format);
    writeFactory->lpVtbl->Release(writeFactory);
    factory->lpVtbl->Release(factory);
    if (wic) IWICImagingFactory_Release(wic);
    CoUninitialize();
    return 0;
}
