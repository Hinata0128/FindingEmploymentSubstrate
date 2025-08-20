#pragma once

// 警告についてのコード分析を無効にする.4005:再定義.
#pragma warning(disable:4005)

// ヘッダ読込.
#include <D3DX11.h>
#include <D3D11.h>
#include <D3DX10.h>    // 「D3DX～」の定義使用時に必要.
#include <D3D10.h>
#include <tchar.h> // _T() のために必要

// ライブラリ読み込み.
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "d3dx11.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dx10.lib")    // 「D3DX～」の定義使用時に必要.


// MyMacro.h はプロジェクト内で別途定義されている必要があります。
// 例:
// #define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p)=nullptr; } }
// #define _ASSERT_EXPR(cond, msg) // 実際のアサーション実装 (例: assert(cond) またはカスタムログ)
// const float WND_W = 1280.0f;
// const float WND_H = 720.0f;
// const float FPS = 60.0f;
#include "MyMacro.h"


/**************************************************
* DirectX11 セットアップ (静的アクセス用クラス).
**/
class CDirectX11
{
public:
    // DirectX11構築. (静的メソッド)
    static HRESULT Create(HWND hWnd);
    // DirectX11解放. (静的メソッド)
    static void Release();

    // 深度（Ｚ）テストON/OFF切り替え. (静的メソッド)
    static void SetDepth(bool flag);
    // アルファブレンドON/OFF切り替え. (静的メソッド)
    static void SetAlphaBlend(bool flag);

    // バックバッファクリア関数. (静的メソッド)
    static void ClearBackBuffer();
    // 表示. (静的メソッド)
    static void Present();

    // デバイスを取得. (静的メソッド)
    static ID3D11Device* GetDevice() { return m_pDevice11; }
    // デバイスコンテキストを取得. (静的メソッド)
    static ID3D11DeviceContext* GetContext() { return m_pContext11; }
    // スワップチェインを取得. (静的メソッド)
    static IDXGISwapChain* GetSwapChain() { return m_pSwapChain; }

private:
    // コンストラクタとデストラクタを private にして、直接インスタンス化を禁止.
    CDirectX11(); // 定義は不要、実装も空でOK
    ~CDirectX11(); // 定義は不要、実装も空でOK

    // コピーコンストラクタと代入演算子を削除して、コピーを禁止.
    CDirectX11(const CDirectX11& rhs) = delete;
    CDirectX11& operator=(const CDirectX11& rhs) = delete;

private:
    // デバイスとスワップチェイン作成. (静的メソッド)
    static HRESULT CreateDeviceAndSwapChain(
        HWND hWnd, UINT uFPS, UINT uWidth, UINT uHeight);

    // バックバッファ作成:カラー用レンダーターゲットビュー作成. (静的メソッド)
    static HRESULT CreateColorBackBufferRTV();

    // バックバッファ作成:デプスステンシル用レンダーターゲットビュー作成. (静的メソッド)
    static HRESULT CreateDepthStencilBackBufferRTV();

    // ラスタライザ作成. (静的メソッド)
    static HRESULT CreateRasterizer();

    // デプスステンシルステート作成. (静的メソッド)
    static HRESULT CreateDepthStencilState();

    // アルファブレンドステート作成. (静的メソッド)
    static HRESULT CreateAlphaBlendState();

private:
    // すべてのDirectXリソースを静的メンバとして管理.
    static ID3D11Device* m_pDevice11;            // デバイスオブジェクト.
    static ID3D11DeviceContext* m_pContext11;    // デバイスコンテキスト.
    static IDXGISwapChain* m_pSwapChain;         // スワップチェーン.
    static ID3D11RenderTargetView* m_pBackBuffer_TexRTV;    // レンダーターゲットビュー.
    static ID3D11Texture2D* m_pBackBuffer_DSTex;    // デプスステンシル用テクスチャ.
    static ID3D11DepthStencilView* m_pBackBuffer_DSTexDSV;    // デプスステンシルビュー.

    // 深度（Ｚ）テスト設定.
    static ID3D11DepthStencilState* m_pDepthStencilStateOn;    // 有効設定.
    static ID3D11DepthStencilState* m_pDepthStencilStateOff;    // 無効設定.

    // アルファブレンド.
    static ID3D11BlendState* m_pAlphaBlendOn;    // 有効設定.
    static ID3D11BlendState* m_pAlphaBlendOff;    // 無効設定.
};
