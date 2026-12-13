#include "Collision.h"

#include <algorithm>
#include <cmath>

namespace GGengine
{
    bool ResolveSphereGroundCollision(DirectX::XMFLOAT3& position, float radius,
                                      float groundHeight, float groundHalfSize) noexcept
    {
        const float minimumHeight = groundHeight + radius;
        if (position.x >= -groundHalfSize && position.x <= groundHalfSize &&
            position.z >= -groundHalfSize && position.z <= groundHalfSize &&
            position.y < minimumHeight)
        {
            position.y = minimumHeight;
            return true;
        }
        return false;
    }

    bool ResolveSphereBoxCollision(DirectX::XMFLOAT3& position, float radius,
                                   const DirectX::XMFLOAT3& boxCenter,
                                   const DirectX::XMFLOAT3& boxHalfSize,
                                   DirectX::FXMMATRIX boxTransform) noexcept
    {
        using namespace DirectX;

        XMVECTOR scale, rotation, translation;
        if (!XMMatrixDecompose(&scale, &rotation, &translation, boxTransform))
            return false;

        const XMVECTOR center = XMVector3TransformCoord(XMLoadFloat3(&boxCenter), boxTransform);
        XMFLOAT3 localPosition;
        XMStoreFloat3(&localPosition, XMVector3InverseRotate(
            XMVectorSubtract(XMLoadFloat3(&position), center), rotation));

        XMFLOAT3 extents;
        XMStoreFloat3(&extents, XMVectorMultiply(XMLoadFloat3(&boxHalfSize), XMVectorAbs(scale)));
        const XMFLOAT3 closest = {
            std::clamp(localPosition.x, -extents.x, extents.x),
            std::clamp(localPosition.y, -extents.y, extents.y),
            std::clamp(localPosition.z, -extents.z, extents.z)
        };
        const float deltaX = localPosition.x - closest.x;
        const float deltaY = localPosition.y - closest.y;
        const float deltaZ = localPosition.z - closest.z;
        const float distanceSquared = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
        if (distanceSquared >= radius * radius)
            return false;

        if (distanceSquared > 0.0f)
        {
            const float distance = std::sqrt(distanceSquared);
            const float correction = (radius - distance) / distance;
            localPosition.x += deltaX * correction;
            localPosition.y += deltaY * correction;
            localPosition.z += deltaZ * correction;
        }
        else
        {
            const float distanceX = extents.x - std::abs(localPosition.x);
            const float distanceY = extents.y - std::abs(localPosition.y);
            const float distanceZ = extents.z - std::abs(localPosition.z);
            if (distanceX <= distanceY && distanceX <= distanceZ)
                localPosition.x = (localPosition.x < 0.0f ? -1.0f : 1.0f) * (extents.x + radius);
            else if (distanceY <= distanceZ)
                localPosition.y = (localPosition.y < 0.0f ? -1.0f : 1.0f) * (extents.y + radius);
            else
                localPosition.z = (localPosition.z < 0.0f ? -1.0f : 1.0f) * (extents.z + radius);
        }

        XMStoreFloat3(&position, XMVectorAdd(center, XMVector3Rotate(XMLoadFloat3(&localPosition), rotation)));
        return true;
    }
}