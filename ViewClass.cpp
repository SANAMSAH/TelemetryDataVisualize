// ViewClass.cpp : implementation file
//

#include "stdafx.h"
#include "TelemetryDataVisualiz.h"
#include "ViewClass.h"
#include "afxdialogex.h"
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")
// CViewClass dialog

BEGIN_MESSAGE_MAP(CViewClass, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()
CViewClass::CViewClass()
{

}

CViewClass::~CViewClass()
{
	Cleanup();
}

int CViewClass::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!Initialize())
		AfxMessageBox(_T("DirectX initialization failed"));

	return 0;
}

BOOL CViewClass::Initialize()
{

	if (FAILED(InitDeviceAndSwapChain()))
		return FALSE;

	
	CreateCube();
	SetupMatrices();
	LoadShaders();
	CreateConstantBuffer();

	return TRUE;
}

HRESULT CViewClass::InitDeviceAndSwapChain()
{
	DXGI_SWAP_CHAIN_DESC scd = {};
	scd.BufferCount = 1;
	scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	scd.OutputWindow = this->GetSafeHwnd();
	scd.SampleDesc.Count = 1;
	scd.Windowed = TRUE;
	scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	D3D_FEATURE_LEVEL featureLevel;

	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr, 0,
		D3D11_SDK_VERSION,
		&scd,
		&m_pSwapChain,
		&m_pd3dDevice,
		&featureLevel,
		&m_pImmediateContext);

	if (FAILED(hr)) return hr;
	ID3D11Texture2D* pBackBuffer = nullptr;
	m_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
	m_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &m_pRenderTargetView);
	pBackBuffer->Release();

	m_pImmediateContext->OMSetRenderTargets(1, &m_pRenderTargetView, nullptr);

	RECT rc;
	GetClientRect(&rc);

	D3D11_VIEWPORT vp;
	vp.TopLeftX = 0;
	vp.TopLeftY = 0;
	vp.Width = static_cast<FLOAT>(rc.right - rc.left);
	vp.Height = static_cast<FLOAT>(rc.bottom - rc.top);
	vp.MinDepth = 0.0f;
	vp.MaxDepth = 1.0f;
	m_pImmediateContext->RSSetViewports(1, &vp);

	return S_OK;
}

void CViewClass::OnPaint()
{
	CPaintDC dc(this);
	Render();
}

void CViewClass::Render()
{
	ClearScreen();

	m_pImmediateContext->IASetInputLayout(m_pVertexLayout);
	m_pImmediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	UINT stride = sizeof(SimpleVertex);
	UINT offset = 0;
	m_pImmediateContext->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &stride, &offset);
	m_pImmediateContext->IASetIndexBuffer(m_pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);

	m_pImmediateContext->VSSetShader(m_pVertexShader, nullptr, 0);
	m_pImmediateContext->VSSetConstantBuffers(0, 1, &m_pConstantBuffer);
	m_pImmediateContext->PSSetShader(m_pPixelShader, nullptr, 0);

	XMMATRIX rotX = XMMatrixRotationX(m_pitch);
	XMMATRIX rotY = XMMatrixRotationY(m_yaw);
	XMMATRIX rotZ = XMMatrixRotationZ(m_roll);
	m_World = rotZ * rotY * rotX;
	
	ConstantBuffer cb;
	cb.mWorld = XMMatrixTranspose(m_World);
	cb.mView = XMMatrixTranspose(m_View);
	cb.mProjection = XMMatrixTranspose(m_Projection);
	m_pImmediateContext->UpdateSubresource(m_pConstantBuffer, 0, nullptr, &cb, 0, 0);

	m_pImmediateContext->DrawIndexed(36, 0, 0);
	m_pSwapChain->Present(1, 0);
	
}


void CViewClass::ClearScreen()
{
	float clearColor[4] = { 0.1f, 0.1f, 0.3f, 1.0f };
	m_pImmediateContext->ClearRenderTargetView(m_pRenderTargetView, clearColor);
}

void CViewClass::OnDestroy()
{
	Cleanup();
	CWnd::OnDestroy();
}

void CViewClass::Cleanup()
{
	if (m_pRenderTargetView) { m_pRenderTargetView->Release(); m_pRenderTargetView = nullptr; }
	if (m_pSwapChain) { m_pSwapChain->Release(); m_pSwapChain = nullptr; }
	if (m_pImmediateContext) { m_pImmediateContext->Release(); m_pImmediateContext = nullptr; }
	if (m_pd3dDevice) { m_pd3dDevice->Release(); m_pd3dDevice = nullptr; }
}

void CViewClass::CreateCube()
{
	SimpleVertex vertices[] =
	{
		{ XMFLOAT3(-1.0f, -1.0f, -1.0f), XMFLOAT4(1, 0, 0, 1) },
		{ XMFLOAT3(-1.0f, +1.0f, -1.0f), XMFLOAT4(0, 1, 0, 1) },
		{ XMFLOAT3(+1.0f, +1.0f, -1.0f), XMFLOAT4(0, 0, 1, 1) },
		{ XMFLOAT3(+1.0f, -1.0f, -1.0f), XMFLOAT4(1, 1, 0, 1) },
		{ XMFLOAT3(-1.0f, -1.0f, +1.0f), XMFLOAT4(0, 1, 1, 1) },
		{ XMFLOAT3(-1.0f, +1.0f, +1.0f), XMFLOAT4(1, 0, 1, 1) },
		{ XMFLOAT3(+1.0f, +1.0f, +1.0f), XMFLOAT4(1, 1, 1, 1) },
		{ XMFLOAT3(+1.0f, -1.0f, +1.0f), XMFLOAT4(0, 0, 0, 1) },
	};

	WORD indices[] =
	{
		0,1,2, 0,2,3,
		4,6,5, 4,7,6,
		4,5,1, 4,1,0,
		3,2,6, 3,6,7,
		1,5,6, 1,6,2,
		4,0,3, 4,3,7
	};

	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(vertices);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = vertices;
	m_pd3dDevice->CreateBuffer(&bd, &initData, &m_pVertexBuffer);

	bd.ByteWidth = sizeof(indices);
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	initData.pSysMem = indices;
	m_pd3dDevice->CreateBuffer(&bd, &initData, &m_pIndexBuffer);
}

void CViewClass::SetupMatrices()
{
	XMVECTOR Eye = XMVectorSet(0.0f, 2.0f, -6.0f, 0.0f);
	XMVECTOR At = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	XMVECTOR Up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

	m_View = XMMatrixLookAtLH(Eye, At, Up);

	RECT rc;
	GetClientRect(&rc);
	float aspect = (float)(rc.right - rc.left) / (rc.bottom - rc.top);
	m_Projection = XMMatrixPerspectiveFovLH(XM_PIDIV4, aspect, 0.01f, 100.0f);
}

void CViewClass::LoadShaders()
{
	const char* vsCode =
		"cbuffer ConstantBuffer : register(b0) {"
		"matrix mWorld; matrix mView; matrix mProjection; };"
		"struct VS_INPUT { float3 Pos : POSITION; float4 Color : COLOR; };"
		"struct PS_INPUT { float4 Pos : SV_POSITION; float4 Color : COLOR; };"
		"PS_INPUT VSMain(VS_INPUT input) {"
		"    PS_INPUT output;"
		"    float4 pos = float4(input.Pos, 1.0f);"
		"    output.Pos = mul(pos, mWorld);"
		"    output.Pos = mul(output.Pos, mView);"
		"    output.Pos = mul(output.Pos, mProjection);"
		"    output.Color = input.Color;"
		"    return output; }";

	const char* psCode =
		"struct PS_INPUT { float4 Pos : SV_POSITION; float4 Color : COLOR; };"
		"float4 PSMain(PS_INPUT input) : SV_TARGET { return input.Color; }";

	ID3DBlob* vsBlob = nullptr;
	ID3DBlob* psBlob = nullptr;

	CompileShaderFromString(vsCode, "VSMain", "vs_4_0", &vsBlob);
	m_pd3dDevice->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &m_pVertexShader);

	CompileShaderFromString(psCode, "PSMain", "ps_4_0", &psBlob);
	m_pd3dDevice->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &m_pPixelShader);

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(SimpleVertex, Pos), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(SimpleVertex, Color), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	m_pd3dDevice->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &m_pVertexLayout);

	vsBlob->Release();
	psBlob->Release();
}
void CViewClass::CreateConstantBuffer()
{
	D3D11_BUFFER_DESC cbd = {};
	cbd.Usage = D3D11_USAGE_DEFAULT;
	cbd.ByteWidth = sizeof(ConstantBuffer);
	cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	m_pd3dDevice->CreateBuffer(&cbd, nullptr, &m_pConstantBuffer);
}

HRESULT CViewClass::CompileShaderFromString(const char * shaderCode, LPCSTR entryPoint, LPCSTR shaderModel, ID3DBlob ** blobOut)
{
	ID3DBlob* errorBlob = nullptr;
	HRESULT hr = D3DCompile(shaderCode, strlen(shaderCode), nullptr, nullptr, nullptr,
		entryPoint, shaderModel, 0, 0, blobOut, &errorBlob);
	if (FAILED(hr)) {
		if (errorBlob) {
			OutputDebugStringA((char*)errorBlob->GetBufferPointer());
			errorBlob->Release();
		}
	}
	return hr;
}





