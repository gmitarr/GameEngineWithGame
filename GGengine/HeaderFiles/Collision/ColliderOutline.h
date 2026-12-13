#pragma once

#include "IDrawable.h"
#include <vector>

/* You can’t create a ColliderOutline directly. 
   It inherits the pure virtual GetTransformXM() from IDrawable, making it an abstract class.
   BoxColliderOutline and SphereColliderOutline each implement that method, so you can create those. 
   You can also use a ColliderOutline pointer or reference to refer to either one and call its GetTransformXM() or Draw() through it.*/
namespace GGengine
{
    class GGENGINE_API ColliderOutline : public IDrawable
    {
    protected:
        ColliderOutline(Graphics& graphics,
                        const std::vector<DirectX::XMFLOAT3>& positions,
                        const std::vector<unsigned short>& indices);
    };

    class GGENGINE_API BoxColliderOutline : public ColliderOutline
    {
    public:
        BoxColliderOutline(Graphics& graphics, const IDrawable& object,
                           const DirectX::XMFLOAT3& center, const DirectX::XMFLOAT3& halfSize);
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        const IDrawable& m_object;
        DirectX::XMFLOAT3 m_center;
        DirectX::XMFLOAT3 m_halfSize;
    };

    class GGENGINE_API SphereColliderOutline : public ColliderOutline
    {
    public:
        SphereColliderOutline(Graphics& graphics, const IDrawable& object, float radius);
        DirectX::XMMATRIX GetTransformXM() const noexcept override;

    private:
        const IDrawable& m_object;
        float m_radius;
    };
}

