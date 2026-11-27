/***************************************************************************************************
 * (c) Olympus Youtube
 **************************************************************************************************/
 /**
 @addtogroup GGengine
 @{
 @file       .cpp

 Enter short description here.

 Enter detailed description here.
 * @}
 ***************************************************************************************************/

 /* INCLUDES ***************************************************************************************/

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/

/***************************************************************************************************
 * (c) Olympus Youtube
 **************************************************************************************************/
 /**
 @addtogroup GGengine
 @{
 @file       .h

 Enter short description here.

 Enter detailed description here.
 * @}
 ***************************************************************************************************/
#pragma once

 /* INCLUDES ***************************************************************************************/
 #include "IBindable.h"
 #include "Graphics.h"
 #include <DirectXMath.h>
 #include "IndexBuffer.h"

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/
namespace GGengine
{

class GGENGINE_API IBindable;

    
class GGENGINE_API IDrawable
{
    private:
    const IndexBuffer *m_pIndexBuffer = nullptr;
    std::vector<std::unique_ptr<IBindable>> m_binds;

    public:

    IDrawable() = default;
    IDrawable(const IDrawable&) = delete;
    IDrawable& operator=(const IDrawable&) = delete;  // Prevent copy assignment

    virtual DirectX::XMMATRIX GetTransformXM() const noexcept = 0;
    virtual VOID Draw(Graphics &graphics) const noexcept;
    VOID AddBind(std::unique_ptr<IBindable> bind) noexcept;
    VOID AddIndexBuffer(std::unique_ptr<class IndexBuffer> ibuf) noexcept;
    virtual ~IDrawable() = default;

    protected:
    VOID BindAll(Graphics &graphics) const noexcept;
};

} // namespace GGengine

/* PROTOTYPES *************************************************************************************/




/* PROTOTYPES *************************************************************************************/
