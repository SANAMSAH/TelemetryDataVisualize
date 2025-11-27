
/***************************************************************************************
* @ClassName	    CViewClass
* @Description      This  class is used for show a object and  move our object(rotaed) acording to  m_pitch , m_roll, m_yaw.
* @author			SANAM SAH
* @Member			Variable: See below
*                   Function: See below
* @exception
* @see
* @version			1.0
****************************************************************************************/

#pragma once
#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;
// CViewClass dialog
// Structures
struct SimpleVertex {
	XMFLOAT3 Pos;
	XMFLOAT4 Color;
};

struct ConstantBuffer {
	XMMATRIX mWorld;
	XMMATRIX mView;
	XMMATRIX mProjection;
};


class CViewClass : public CWnd
{
public:
	CViewClass();
	virtual ~CViewClass();

	BOOL Initialize();
	void Render();
	void Cleanup();
	void CreateCube();
	void SetupMatrices();
	void LoadShaders();
	void CreateConstantBuffer();
	HRESULT CompileShaderFromString(const char* shaderCode, LPCSTR entryPoint, LPCSTR shaderModel, ID3DBlob** blobOut);
	float                   m_pitch = 0.0f;
	float                   m_roll = 0.0f;
	float                   m_yaw = 0.0f;
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnDestroy();

private:
	HRESULT InitDeviceAndSwapChain();
	void ClearScreen();

	// DirectX variables
	ID3D11Device*           m_pd3dDevice = nullptr;
	ID3D11DeviceContext*    m_pImmediateContext = nullptr;
	IDXGISwapChain*         m_pSwapChain = nullptr;
	ID3D11RenderTargetView* m_pRenderTargetView = nullptr;
	// Buffers
	ID3D11Buffer*           m_pVertexBuffer = nullptr;
	ID3D11Buffer*           m_pIndexBuffer = nullptr;
	ID3D11Buffer*           m_pConstantBuffer = nullptr;

	// Shaders
	ID3D11VertexShader*     m_pVertexShader = nullptr;
	ID3D11PixelShader*      m_pPixelShader = nullptr;
	ID3D11InputLayout*      m_pVertexLayout = nullptr;

	// Matrices
	XMMATRIX                m_World;
	XMMATRIX                m_View;
	XMMATRIX                m_Projection;
	
};