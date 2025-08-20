#pragma once

// 警告についてのコード分析を無効にする.4005:再定義.
#pragma warning(disable:4005)

// DirectX9.
#include <d3dx9.h>

// ライブラリ読み込み.
#pragma comment( lib, "winmm.lib" )
// DirectX9.
#pragma comment( lib, "d3d9.lib" )
#pragma comment( lib, "d3dx9.lib" )


/**************************************************
*	DirectX9 セットアップ (静的アクセス用クラス).
**/
class CDirectX9
{
public:
	// DirectX9構築. (静的メソッド)
	static HRESULT Create(HWND hWnd);
	// DirectX9解放. (静的メソッド)
	static void Release();

	// デバイスオブジェクトを取得. (静的メソッド)
	static LPDIRECT3DDEVICE9 GetDevice() { return m_pDevice9; }

private:
	// コンストラクタとデストラクタを private にして、直接インスタンス化を禁止.
	CDirectX9();
	~CDirectX9();

	// 生成やコピーを削除して、コピーを禁止.
	CDirectX9(const CDirectX9& rhs) = delete;
	CDirectX9& operator = (const CDirectX9& rhs) = delete;

private:
	// デバイスオブジェクトを静的メンバとして管理.
	static LPDIRECT3DDEVICE9	m_pDevice9;	// デバイスオブジェクト.
};
