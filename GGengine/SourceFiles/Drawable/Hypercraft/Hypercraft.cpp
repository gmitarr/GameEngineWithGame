/**
 * @file Hypercraft.cpp
 * @brief Implements the Hypercraft type.
 * @author Gmitar / Chilly Youtube / Olympus Youtube
 *
 * Part of the GameEngineWithGame project.
 */

#include "Hypercraft.h"
#include "IndexBuffer.h"
#include "VertexBuffer.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "InputLayout.h"
#include "Topology.h"
#include "TransformCbuf.h"

namespace GGengine 
{
    Hypercraft::Hypercraft(Graphics &graphics, Window& window)
        : m_window(window)
    {
        struct Vertex
        {
            struct
            {
                float x;
                float y;
                float z;
            } pos;
            struct
            {
                float r;
                float g;
                float b;
            } color;
        };

    const std::vector<Vertex> vertices =
    {
        // fuselage gmitar
        {{ 3.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 0.0f, 3.0f, -3.0f}, {0.0f, 0.0f, 1.0f}},
        {{ 0.0f, 0.0f, 10.0f}, {1.0f, 0.0f, 0.0f}},
        {{-3.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 1.0f}},
        // left gun
        {{ 3.2f, -1.0f, -3.0f}, {0.0f, 0.0f, 1.0f}},
        {{ 3.2f, -1.0f, 11.0f}, {0.0f, 1.0f, 0.0f}},
        {{ 2.0f,  1.0f,  2.0f}, {1.0f, 0.0f, 0.0f}},
        // right gun
        {{-3.2f, -1.0f, -3.0f}, {0.0f, 0.0f, 1.0f}},
        {{-3.2f, -1.0f, 11.0f}, {0.0f, 1.0f, 0.0f}},
        {{-2.0f,  1.0f,  2.0f}, {1.0f, 0.0f, 0.0f}},

        // // fuselage AII
        // { 0.0f, 0.0f, -1.0f }, // nose
        // { -0.5f, 0.5f, 0.0f }, // left wing tip
        // { 0.5f, 0.5f, 0.0f }, // right wing tip
        // { -0.5f, -0.5f, 0.0f }, // left tail tip
        // { 0.5f, -0.5f, 0.0f }, // right tail tip
        // { 0.0f, 1.0f, 1.0f }, // top fin tip
        // { 0.0f, -1.0f, 1.0f } // bottom fin tip
    };

    AddBind( std::make_unique<VertexBuffer>(graphics, vertices));

    auto pvs = std::make_unique<VertexShader>(graphics, L"/Shaders/VertexShader_HYPERCRAFT.cso");

    auto pvsbc = pvs->GetBytecode();
    AddBind(std::move(pvs));

    AddBind(std::make_unique<PixelShader>(graphics, L"/Shaders/PixelShader_HYPERCRAFT.cso"));

    const std::vector<unsigned short> indices =
    {
        0, 1, 2,    // fuselage
        2, 1, 3,
        3, 1, 0,
        0, 2, 3,
        4, 5, 6,    // wings
        7, 8, 9,
        4, 6, 5,    // reverse sides so the guns render from either direction
        7, 9, 8,
    };

    AddIndexBuffer(std::make_unique<IndexBuffer>(graphics, indices));

    const std::vector<D3D11_INPUT_ELEMENT_DESC> ied =
    {
        {"Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"Color", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    AddBind(std::make_unique<InputLayout>(graphics, ied, pvsbc.Get()));
    AddBind(std::make_unique<Topology>(graphics, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
    AddBind(std::make_unique<TransformCbuf>(graphics, *this));
}

VOID Hypercraft::Update() noexcept
{
    const auto mousePosition = m_window.GetMousePosition();
    if (!m_hasLastMousePosition)
    {
        m_lastMousePosition = *mousePosition;
        m_hasLastMousePosition = true;
        return;
    }

    const LONG deltaX = mousePosition->x - m_lastMousePosition.x;
    const LONG deltaY = mousePosition->y - m_lastMousePosition.y;
    constexpr float sensitivity = 0.01f;

    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000)
    {
        m_rotation.y += deltaX * (-1)*sensitivity; // -1 for inverted behaviour
        m_rotation.x += deltaY * sensitivity;
    }
    if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
    {
        m_rotation.z += deltaX * sensitivity;
    }
    
    const INT wheelDelta = m_window.TakeMouseWheelDelta();
    m_depth -= static_cast<float>(wheelDelta) / WHEEL_DELTA;
    if (m_depth < 5.0f) m_depth = 5.0f;
    if (m_depth > 35.0f) m_depth = 35.0f;


    m_lastMousePosition = *mousePosition;
}

DirectX::XMMATRIX Hypercraft::GetTransformXM() const noexcept
{
    return
    DirectX::XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z) *
    DirectX::XMMatrixTranslation(0.0f, 0.0f, m_depth);
}
}