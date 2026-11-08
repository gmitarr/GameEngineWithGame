

#pragma once

#include "IDrawable.h"
#include <random>

namespace GGengine
{

    class GGENGINE_API Box : public IDrawable
    {
    private:
        // distance from the center
        float r;
        float roll = 0.0f;
        float pitch = 0.0f;
        float yaw = 0.0f;

        // position
        float theta;
        float phi;
        float chi;

        /* movement */
        // box center
        float droll;
        float dpitch;
        float dyaw;
        // world center
        float dtheta;
        float dphi;
        float dchi;

        // model transform
        // DirectX::XMFLOAT3X3 m_modelTransform;

    public:
        Box(Graphics &graphics, std::mt19937 &rng,
            std::uniform_real_distribution<float> &adist,
            std::uniform_real_distribution<float> &ddist,
            std::uniform_real_distribution<float> &odist,
            std::uniform_real_distribution<float> &rdist);

        VOID Update(float dt) noexcept;
        DirectX::XMMATRIX GetTransformXM() const noexcept override;
    };

}

// #pragma once
// #include "Drawable.h"
// #include <DirectXMath.h>

// namespace GGengine
// {

// class Box : public Drawable
// {
// public:
//     Box(Graphics &graphics);
//     DirectX::XMMATRIX GetTransformXM() const noexcept override;

// private:
//     DirectX::XMFLOAT4X4 m_transform;
// };

// } // namespace GGengine
