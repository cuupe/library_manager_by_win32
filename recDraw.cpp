//#include "recDraw.h"


//VOID DrawButton()
//{
//    if (!g_pRenderTarget) return;
//
//    g_pRenderTarget->BeginDraw();
//    g_pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));
//
//    // 按钮矩形
//    D2D1_RECT_F buttonRect = D2D1::RectF(10.0f, 10.0f, 110.0f, 50.0f);
//
//    // 圆角矩形
//    D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(buttonRect, 10.0f, 10.0f);
//
//    // 按钮颜色
//    D2D1_COLOR_F buttonColor = isHovered ? D2D1::ColorF(D2D1::ColorF::LightGray) : D2D1::ColorF(D2D1::ColorF::Gray);
//    g_pBrush->SetColor(buttonColor);
//
//    // 绘制圆角矩形
//    g_pRenderTarget->FillRoundedRectangle(roundedRect, g_pBrush);
//
//    // 绘制按钮文本
//    g_pRenderTarget->DrawTextW(
//        L"Button", // 文本
//        wcslen(L"Button"), // 文本长度
//        g_pTextFormat,     // 文本格式
//        buttonRect,        // 布局矩形
//        g_pTextBrush       // 文本画刷
//    );
//
//    g_pRenderTarget->EndDraw();
//}

