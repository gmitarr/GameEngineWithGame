/***************************************************************************************************
 * (c) ChillyTomatoNoodle Youtube
 **************************************************************************************************/
/**
 @addtogroup GGengine
 @{
 @file       Graphics.h

 This is an attempt to code Graphics and print it to the Window.
 I think we still dont really have input handling of mouse and keyboard.

 Enter detailed description here.
 * @}
 ***************************************************************************************************/
#ifndef GRAPHICS_H
#define GRAPHICS_H

// System libraries
#include <d3d11.h>
#include <d3dcompiler.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <wrl.h>
#include <cmath>
#include <DirectXMath.h>
// Private libraries
#include "pch.h"
#include "Window.h"
#include "ErrorHandler.h"
/***************************************************************************************/

#include "Window.h" // Include the Window header file

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "D3DCompiler.lib")

// Define this macro to suppress rotation
#define SUPPRESS_ROTATION 0

/***************************************************************************************/

/* INCLUDES ***************************************************************************************/

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

//class IBindable;
namespace GGengine
{

	class GGENGINE_API Graphics
	{
		friend class IBindable;

	public:
		Graphics(HWND hWnd, Window *window);
		~Graphics();

		/** What we are  doing here is we ensure that Copy Constructors
		 * can't be called on objects of Graphics type. */
		Graphics(const Graphics &) = delete;
		Graphics &operator=(const Graphics &) = delete;

		/**
		 * @brief Creates a constant buffer for the transformation matrix.
		 *
		 * This method initializes a constant buffer that will be used to store
		 * the transformation matrix for rendering. The buffer is created with
		 * the specified rotation angle.
		 *
		 * @param angle The rotation angle for the transformation matrix.
		 */
		VOID CreateConstantBuffer(float angle);

		VOID SetProjection(DirectX::FXMMATRIX proj) noexcept;
		DirectX::XMMATRIX GetProjection() const noexcept;
		VOID SetView(DirectX::FXMMATRIX view) noexcept;
		DirectX::XMMATRIX GetView() const noexcept;

		/**
		 * @brief Creates a constant buffer for the transformation matrix using DirectXMath.
		 *
		 * This method initializes a constant buffer that will be used to store
		 * the transformation matrix for rendering. The buffer is created with
		 * the specified rotation angle using DirectXMath for matrix calculations.
		 *
		 * @param angle The rotation angle for the transformation matrix.
		 */
		VOID CreateConstantBufferWithDirectXMath(float angle);
		VOID CreateConstantBufferWithDirectXMathandMousePosition(float angle, LPPOINT MousePosition, float zoomLevel);

		// Important methods
		VOID EndFrame();
		VOID ClearBuffer(float red, float green, float blue) noexcept;
		void SetAlphaBlendingEnabled(bool enabled) noexcept;
		void SetDepthWriteEnabled(bool enabled) noexcept;
		bool SetAntiAliasingEnabled(bool enabled) noexcept;
		bool IsAntiAliasingEnabled() const noexcept;
		bool IsAntiAliasingSupported() const noexcept;
		void SetVSyncEnabled(bool enabled) noexcept;
		bool IsVSyncEnabled() const noexcept;

		// Exercises
		VOID DrawTestTriangle(float offset1, float offset2, float offset3);
		VOID DrawTestHexagonWithoutIndices(float wobble);
		VOID DrawTestHexagonWithIndices(float wobble, LPPOINT MousePosition);
		VOID DrawTestCube(float angle, LPPOINT MousePosition, float zoomLevel);
		// VOID DrawTestCube(float angle);
		// std::wstring FindExePath();
		VOID DrawIndexed(UINT count) 
		{
			m_pContext->DrawIndexed(count, 0u, 0u);
		}
		
		HWND getWindowHandle() const { return m_hWnd; }

	private:

		DirectX::XMMATRIX m_projection = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX m_view = DirectX::XMMatrixIdentity();







		// Using com ptr like in chilly youtube tutorial part 16
		// 1st Reason is it calls release on its own when it leaves scope
		// 2nd Reason it overloads the adress of "&" operator and returns the adress of the Object it points to not the adress of the pointer
		// also it releases the underlying pointer
		// 3rd Reason is

		// We use pDevice to create stuff and pContext issues commands
		Microsoft::WRL::ComPtr<ID3D11Device> m_pDevice; 
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_pContext;

		Microsoft::WRL::ComPtr<IDXGISwapChain> m_pSwap;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_pTarget;
		Microsoft::WRL::ComPtr<ID3D11BlendState> m_pAlphaBlendState;
		Microsoft::WRL::ComPtr<ID3D11Texture2D> m_pBackBuffer;
		Microsoft::WRL::ComPtr<ID3D11Texture2D> m_pMultisampledColor;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_pMultisampledTarget;
		Microsoft::WRL::ComPtr<ID3D11Buffer> m_pConstantBuffer;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_pDepthStencilView;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_pMultisampledDepthStencilView;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_pDepthStencilState;
		Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_pDepthReadState;
		UINT m_sampleCount = 1u;
		UINT m_sampleQuality = 0u;
		bool m_antiAliasingEnabled = false;
		bool m_vSyncEnabled = true;
		HWND m_hWnd;
		Window *m_MainWindow;
	};

} // end namespace GGengine

#endif // GRAPHICS_H

/* PROTOTYPES *************************************************************************************/
