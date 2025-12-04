#include "D2dFc.h"
#pragma comment(lib, "D2d1.lib")
#pragma comment(lib, "dwrite.lib")
ID2D1Factory* g_pDirect2dFactory = nullptr; // Direct2D 工厂对象
ID2D1HwndRenderTarget* g_pRenderTarget = nullptr; // Direct2D 渲染目标
IDWriteTextFormat* g_pTextFormat = nullptr; // 文本格式对象
ID2D1SolidColorBrush* g_pBrush = nullptr; // 按钮背景画刷
ID2D1SolidColorBrush* g_pTextBrush = nullptr; // 文本画刷
IDWriteFactory* g_pDWriteFactory = nullptr; // DirectWrite 工厂对象
IDWriteTextLayout* g_pTextLayout = nullptr;
extern int WW;
extern int WH;

// 初始化Direct2D
HRESULT InitDirect2D(HWND hwnd)
{
    HRESULT hr = S_OK;

    // 创建 Direct2D 工厂
    hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
        &g_pDirect2dFactory);
    if (FAILED(hr)) return hr;
    // 创建 DirectWrite 工厂
    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&g_pDWriteFactory)
    );
    if (FAILED(hr)) return hr;
    RECT rc;
    GetClientRect(hwnd, &rc);
    // 创建 Direct2D 渲染目标
    D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);
    // 创建渲染目标，并传递 DPI 值
    hr = g_pDirect2dFactory->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(hwnd, size),
        &g_pRenderTarget
    );
    if (FAILED(hr)) return hr;
    //抗锯齿
    g_pRenderTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    g_pRenderTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
    hr = g_pDWriteFactory->CreateTextFormat(
        L"Segoe UI", // 字体名称
        nullptr,     // 字体集合
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        16.f,    // 缩放后的字体大小
        L"en-us",    // 语言
        &g_pTextFormat
    );
    if (FAILED(hr)) return hr;
    FLOAT maxWidth = 300.0f; // 文本布局的最大宽度
    FLOAT maxHeight = 200.0f; // 文本布局的最大高度
    hr = g_pDWriteFactory->CreateTextLayout(
        L"Hello, DirectWrite!", // 文本内容
        wcslen(L"Hello, DirectWrite!"), // 文本长度
        g_pTextFormat, // 文本格式
        maxWidth, maxHeight, // 布局区域的宽度和高度
        &g_pTextLayout
    );
    if (FAILED(hr)) {
        return hr;
    }
    // 创建背景画刷
    hr = g_pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightGray), &g_pBrush);
    if (FAILED(hr)) return hr;
    // 创建文本画刷
    hr = g_pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &g_pTextBrush);
    if (FAILED(hr)) return hr;

    return hr;
}

VOID EXIT_D2D() {
    if (g_pBrush) g_pBrush->Release();
    if (g_pTextBrush) g_pTextBrush->Release();
    if (g_pTextFormat) g_pTextFormat->Release();
    if (g_pRenderTarget) g_pRenderTarget->Release();
    if (g_pDirect2dFactory) g_pDirect2dFactory->Release();
    if (g_pDWriteFactory) g_pDWriteFactory->Release();
    if (g_pTextLayout) g_pTextLayout->Release();
}


