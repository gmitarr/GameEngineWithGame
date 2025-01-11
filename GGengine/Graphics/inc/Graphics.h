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
#pragma once

#include <d3d11.h>
#include <directxmath.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <wrl.h>
#include "pch.h"
#include <cmath>



/* INCLUDES ***************************************************************************************/


/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/



namespace GGengine {

	class  GGENGINE_API Graphics
	{
	public:
		Graphics(HWND hWnd);
		~Graphics();

		/** What we are  doing here is we ensure that Copy Constructors
		* can't be called on objects of Graphics type. */
		Graphics(const Graphics&) = delete;
		Graphics& operator=(const Graphics&) = delete;

		VOID EndFrame();  
		VOID ClearBuffer(float red, float green, float blue) noexcept;
		VOID DrawTestTriangle(float offset1, float offset2, float offset3);
		VOID DrawTestHexagonWithoutIndices(float wobble);
		VOID DrawTestHexagonWithIndices(float wobble);
		VOID DrawTestCube(float angle);


		HWND getWindowHandle() const { return m_hWnd; }
		


	private:
		// Using com ptr like in chilly youtube tutorial part 16
		// 1st Reason is it calls release on its own when it leaves scope
		// 2nd Reason it overloads the adress of "&" operator and returns the adress of the Object it points to not the adress of the pointer
		// also it releases the underlying pointer
		// 3rd Reason is 

		//We use pDevice to create stuff and pContext issues commands
		Microsoft::WRL::ComPtr<ID3D11Device>				m_pDevice;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext>			m_pContext;

		Microsoft::WRL::ComPtr<IDXGISwapChain>				m_pSwap;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView>		m_pTarget;
		Microsoft::WRL::ComPtr<ID3D11Buffer>				m_pConstantBuffer;

		HWND m_hWnd;


	};

} //end namespace GGengine 

/* PROTOTYPES *************************************************************************************/

