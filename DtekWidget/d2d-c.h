#ifndef WIDGET_D2D_C_H
#define WIDGET_D2D_C_H
/* Minimal Direct2D 1.0 COM ABI declarations for C. */
typedef struct ID2D1Factory ID2D1Factory;
typedef struct ID2D1HwndRenderTarget ID2D1HwndRenderTarget;
typedef struct ID2D1SolidColorBrush ID2D1SolidColorBrush;
typedef struct ID2D1Brush ID2D1Brush;
typedef struct ID2D1Bitmap ID2D1Bitmap;

typedef struct IDWriteTextFormat IDWriteTextFormat;
typedef struct { FLOAT r,g,b,a; } WIDGET_D2D1_COLOR_F;
typedef struct { FLOAT left,top,right,bottom; } WIDGET_D2D1_RECT_F;
typedef struct { WIDGET_D2D1_RECT_F rect; FLOAT radiusX,radiusY; } WIDGET_D2D1_ROUNDED_RECT;
typedef struct { UINT32 width,height; } WIDGET_D2D1_SIZE_U;
typedef struct { int format,alphaMode; } WIDGET_D2D1_PIXEL_FORMAT;
typedef struct { WIDGET_D2D1_PIXEL_FORMAT pixelFormat; FLOAT dpiX,dpiY; } WIDGET_BITMAP_PROPERTIES;
typedef struct { int type; WIDGET_D2D1_PIXEL_FORMAT pixelFormat; FLOAT dpiX,dpiY; int usage,minLevel; } WIDGET_D2D1_RENDER_TARGET_PROPERTIES;
typedef struct { HWND hwnd; WIDGET_D2D1_SIZE_U pixelSize; int presentOptions; } WIDGET_D2D1_HWND_RENDER_TARGET_PROPERTIES;
typedef struct { int debugLevel; } WIDGET_D2D1_FACTORY_OPTIONS;
#define WIDGET_D2D1_FACTORY_TYPE_SINGLE_THREADED 0
#define WIDGET_D2D1_ANTIALIAS_MODE_ALIASED 1
#define WIDGET_D2D1_DRAW_TEXT_OPTIONS_NONE 0
#define WIDGET_DWRITE_MEASURING_MODE_NATURAL 0
#ifndef D2DERR_RECREATE_TARGET
#define D2DERR_RECREATE_TARGET ((HRESULT)0x8899000CL)
#endif
#define WIDGET_UNUSED(name,n) void (STDMETHODCALLTYPE *name[n])(void)
typedef struct {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ID2D1Factory *, REFIID, void **);
    ULONG (STDMETHODCALLTYPE *AddRef)(ID2D1Factory *);
    ULONG (STDMETHODCALLTYPE *Release)(ID2D1Factory *);
    WIDGET_UNUSED(unused3_13,11);
    HRESULT (STDMETHODCALLTYPE *CreateHwndRenderTarget)(ID2D1Factory *, const WIDGET_D2D1_RENDER_TARGET_PROPERTIES *, const WIDGET_D2D1_HWND_RENDER_TARGET_PROPERTIES *, ID2D1HwndRenderTarget **);
} WidgetD2DFactoryVtbl;
struct ID2D1Factory { const WidgetD2DFactoryVtbl *lpVtbl; };
typedef struct {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ID2D1SolidColorBrush *, REFIID, void **);
    ULONG (STDMETHODCALLTYPE *AddRef)(ID2D1SolidColorBrush *);
    ULONG (STDMETHODCALLTYPE *Release)(ID2D1SolidColorBrush *);
    WIDGET_UNUSED(unused3_7,5);
    void (STDMETHODCALLTYPE *SetColor)(ID2D1SolidColorBrush *, const WIDGET_D2D1_COLOR_F *);
} WidgetD2DBrushVtbl;
struct ID2D1SolidColorBrush { const WidgetD2DBrushVtbl *lpVtbl; };
typedef struct {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ID2D1HwndRenderTarget *, REFIID, void **);
    ULONG (STDMETHODCALLTYPE *AddRef)(ID2D1HwndRenderTarget *);
    ULONG (STDMETHODCALLTYPE *Release)(ID2D1HwndRenderTarget *);
    WIDGET_UNUSED(unused3,1);
    HRESULT (STDMETHODCALLTYPE *CreateBitmap)(ID2D1HwndRenderTarget *, WIDGET_D2D1_SIZE_U, const void *, UINT32, const WIDGET_BITMAP_PROPERTIES *, ID2D1Bitmap **);
    WIDGET_UNUSED(unused5_7,3);
    HRESULT (STDMETHODCALLTYPE *CreateSolidColorBrush)(ID2D1HwndRenderTarget *, const WIDGET_D2D1_COLOR_F *, const void *, ID2D1SolidColorBrush **);
    WIDGET_UNUSED(unused9_16,8);
    void (STDMETHODCALLTYPE *FillRectangle)(ID2D1HwndRenderTarget *, const WIDGET_D2D1_RECT_F *, ID2D1Brush *);
    WIDGET_UNUSED(unused18,1);
    void (STDMETHODCALLTYPE *FillRoundedRectangle)(ID2D1HwndRenderTarget *, const WIDGET_D2D1_ROUNDED_RECT *, ID2D1Brush *);
    WIDGET_UNUSED(unused20_25,6);
    void (STDMETHODCALLTYPE *DrawBitmap)(ID2D1HwndRenderTarget *, ID2D1Bitmap *, const WIDGET_D2D1_RECT_F *, FLOAT, int, const WIDGET_D2D1_RECT_F *);
    void (STDMETHODCALLTYPE *DrawText)(ID2D1HwndRenderTarget *, const WCHAR *, UINT32, IDWriteTextFormat *, const WIDGET_D2D1_RECT_F *, ID2D1Brush *, int, int);
    WIDGET_UNUSED(unused28_44,17);
    void (STDMETHODCALLTYPE *PushAxisAlignedClip)(ID2D1HwndRenderTarget *, const WIDGET_D2D1_RECT_F *, int);
    void (STDMETHODCALLTYPE *PopAxisAlignedClip)(ID2D1HwndRenderTarget *);
    void (STDMETHODCALLTYPE *Clear)(ID2D1HwndRenderTarget *, const WIDGET_D2D1_COLOR_F *);
    void (STDMETHODCALLTYPE *BeginDraw)(ID2D1HwndRenderTarget *);
    HRESULT (STDMETHODCALLTYPE *EndDraw)(ID2D1HwndRenderTarget *, UINT64 *, UINT64 *);
} WidgetD2DTargetVtbl;
struct ID2D1HwndRenderTarget { const WidgetD2DTargetVtbl *lpVtbl; };
#undef WIDGET_UNUSED
static const GUID widgetD2DFactoryIID = {0x06152247,0x6f50,0x465a,{0x92,0x45,0x11,0x8b,0xfd,0x3b,0x60,0x07}};
HRESULT WINAPI D2D1CreateFactory(int factoryType, REFIID riid, const WIDGET_D2D1_FACTORY_OPTIONS *options, void **factory);
#endif
