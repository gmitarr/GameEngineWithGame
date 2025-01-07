#include "Graphics.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DCompiler.lib")

namespace GGengine {

	//Graphics Object Constructor
	Graphics::Graphics(HWND hWnd)
	{
		// Local variable for Error Handling (stack memory)
		HRESULT hresult;
		

		DXGI_SWAP_CHAIN_DESC sd = {};
		sd.BufferDesc.Width = 0;
		sd.BufferDesc.Height = 0;
		sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		sd.BufferDesc.RefreshRate.Numerator = 0;
		sd.BufferDesc.RefreshRate.Denominator = 0;
		sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
		sd.SampleDesc.Count = 1;
		sd.SampleDesc.Quality = 0;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.BufferCount = 1;
		sd.OutputWindow = hWnd;
		sd.Windowed = TRUE;
		sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
		sd.Flags = 0;

		/*********************************************************************************************************************/

		hresult =  D3D11CreateDeviceAndSwapChain(
			nullptr,
			D3D_DRIVER_TYPE_HARDWARE,
			nullptr,
			0,
			nullptr,
			0,
			D3D11_SDK_VERSION,
			&sd, // pointer to a descriptor structure
			&pSwap,
			&pDevice,
			nullptr,
			&pContext
		);
			//check for exception of HRESULT
			//ErrorHandler::CheckHRESULT(DXGI_ERROR_DEVICE_REMOVED, " TEST ERROR ");
			// ErrorHandler::CheckHRESULT(hresult, " D3D11CreateDeviceAndSwapChain() Error Check 1");



		/*********************************************************************************************************************/
		// We can declare this as a normal pointer or a COM
		// ID3D11Resource* pBackBuffer = nullptr;
		Microsoft::WRL::ComPtr<ID3D11Resource> pBackBuffer;

		// BELOW: not needed anymore
		// 0 is the back buffer
		// pSwap->GetBuffer(0, __uuidof(ID3D11Resource), reinterpret_cast<void**>(&pBackBuffer));

		pSwap->GetBuffer(0, __uuidof(ID3D11Resource), &pBackBuffer );

		pDevice->CreateRenderTargetView(
			pBackBuffer.Get(),
			nullptr,
			&pTarget
		);
		pBackBuffer->Release();
	}

	// Destructor
	Graphics::~Graphics()
	{
		if (pContext != nullptr)
		{
			pContext->Release();
		}
		if (pSwap != nullptr)
		{
			pSwap->Release();
		}
		if (pDevice != nullptr)
		{
			pDevice->Release();
		}
		if (pDevice != nullptr)
		{
			pTarget->Release();
		}
		
	}

	/*********************************************************************************************************************/
	void Graphics::EndFrame()
	{
		// Local variable for Error Handling (stack memory)
		//check for exception of HRESULT
		HRESULT hresult;

		hresult = pSwap->Present(1u, 0u);
		// ErrorHandler::CheckHRESULT(hresult, "IDXGISwapChain *pSwap");

	}
	/*********************************************************************************************************************/
	VOID Graphics::ClearBuffer(float red, float green, float blue) noexcept
	{
	
		const float color[] = { red, green, blue, 1.0f };
		pContext->ClearRenderTargetView(pTarget.Get(), color);
	
	}
	/*********************************************************************************************************************/
	VOID Graphics::DrawTestTriangle()
	{
		struct Vertex
		{
			float x, y;
		};

		const Vertex vertices[] =
		{
			// 3 vertices for a triangle starting at the center of the window
			{	0.0f	,	0.5f	},	// top of triangle
			{	0.5f	,	-0.5f	},	// right corner
			{	-0.5f	,	-0.5f	}	// bottom left corner


		};
		/*********************************************************************************************************************/

		Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
		D3D11_BUFFER_DESC bd = {};
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.CPUAccessFlags = 0u;
		bd.MiscFlags = 0u;
		bd.ByteWidth = sizeof(vertices);
		bd.StructureByteStride = sizeof(Vertex);
		D3D11_SUBRESOURCE_DATA sd = {};
		sd.pSysMem = vertices;

		// commented out results in errors
		/*ErrorHandler::CheckHRESULT(*/pDevice->CreateBuffer(&bd, &sd, &pVertexBuffer); /*,  "Vertex Error")*/;

		// Bind vertex buffer to pipeline
		const UINT stride = sizeof(Vertex);
		const UINT offset = 0u;
		pContext->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);




		// create pixel shader
		Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
		Microsoft::WRL::ComPtr<ID3DBlob> pBlob;
		// Load bytecode
		// C:\\Users\\Gmitar.Minic\\GGengine\\GGengine\\Gengine\\PixelShader.cso
		HRESULT hr = D3DReadFileToBlob(L"C:\\Users\\gmita\\Pictures\\PROJEKT_GAME_ENGINE\\GGengine\\GGengine\\GGengine\\PixelShader.cso", &pBlob);
		if (FAILED(hr))
		{
			// Handle the error (e.g., file not found)
			MessageBox(nullptr, L"Failed to load PixelShader.cso", L"Error", MB_OK);
		}

		// Create pixelShader
		pDevice->CreatePixelShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pPixelShader);

		//bind pixel shader
		pContext->PSSetShader(pPixelShader.Get(), nullptr, 0u);





		// create a vertex shader
		Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
		// blob is a binary blob of a data
		D3DReadFileToBlob(L"C:\\Users\\gmita\\Pictures\\PROJEKT_GAME_ENGINE\\GGengine\\GGengine\\GGengine\\VertexShader.cso", &pBlob);
		pDevice->CreateVertexShader(pBlob->GetBufferPointer(), pBlob->GetBufferSize(), nullptr, &pVertexShader);

		// bind vertex shader
		pContext->VSSetShader(pVertexShader.Get(), 0, 0);




		// input (vertex) layout (2d position only) (InputLayout Object)
		Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
		const D3D11_INPUT_ELEMENT_DESC ied[] =
		{
			{"Position", 0, DXGI_FORMAT_R32G32_FLOAT,0 ,0,D3D11_INPUT_PER_VERTEX_DATA, 0 }
		};

		pDevice->CreateInputLayout(
			ied, (UINT)std::size(ied),
			pBlob->GetBufferPointer(),
			pBlob->GetBufferSize(),
			&pInputLayout
		);

		pContext->IASetInputLayout(pInputLayout.Get());

		// bind render target
		// we cant use &pTarget since & is overloaded to also release the object it is pointing to, so we need the actual adress of
		//
		pContext->OMSetRenderTargets(1u, pTarget.GetAddressOf(), nullptr);

		pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY::D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// configure viewport
		// 
		D3D11_VIEWPORT viewport;
		viewport.Width = 800;
		viewport.Height = 600;
		viewport.MinDepth = 0;// were not doing depth
		viewport.MaxDepth = 1;//  " "
		viewport.TopLeftX = 0;
		viewport.TopLeftY = 0;
		pContext->RSSetViewports(1u, &viewport);

		// 3 vertices
		pContext->Draw(/*(UINT)std::size(vertices)*/ 3u, 0u);
	}
	/*********************************************************************************************************************/


} // end namespace GGengine