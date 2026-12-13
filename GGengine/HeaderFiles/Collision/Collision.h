#pragma once

#include "pch.h"
#include <DirectXMath.h>

namespace GGengine
{
    GGENGINE_API bool ResolveSphereGroundCollision(DirectX::XMFLOAT3& position, float radius,
                                                   float groundHeight, float groundHalfSize) noexcept;
    GGENGINE_API bool ResolveSphereBoxCollision(DirectX::XMFLOAT3& position, float radius,
                                               const DirectX::XMFLOAT3& boxCenter,
                                               const DirectX::XMFLOAT3& boxHalfSize,
                                               DirectX::FXMMATRIX boxTransform) noexcept;
}