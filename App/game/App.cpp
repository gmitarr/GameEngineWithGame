
#include "App.hpp"
#include "Collision.h"
#include "ColliderOutline.h"

namespace
{
    constexpr float craftRadius = 3.0f;
    constexpr float cameraRadius = 0.05f;

}

namespace App
{
    VOID Game::Start()
    {
        // Boxes
        std::mt19937 rng(std::random_device{}());
        std::uniform_real_distribution<float> adist(0.0f, 3.1415f * 2.0f);
        std::uniform_real_distribution<float> ddist(0.0f, 3.1415f * 2.0f);
        std::uniform_real_distribution<float> odist(0.0f, 3.1415f * 0.3f);
        std::uniform_real_distribution<float> rdist(6.0f, 20.0f);

        for (auto i = 0; i < 80; i++)
        {
            m_boxes.push_back(std::make_unique<GGengine::Box>(m_graphics, rng, adist, ddist, odist, rdist));
            m_graphics.SetProjection(DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5f, 40.0f));
        }

        // Hypercraft
        m_hypercraft = std::make_unique<GGengine::Hypercraft>(m_graphics, m_window);

        m_camera = std::make_unique<GGengine::Camera>(m_window);
        m_menu = std::make_unique<GameMenu>(m_window.GetHWND(), m_graphics);
        m_house = std::make_unique<GGengine::Mesh>(m_graphics, L"Assets/Meshes/house.obj", L"", m_lighting.Sunlight());
        m_house2 = std::make_unique<GGengine::Mesh>(m_graphics, L"Assets/Meshes/house.obj", L"", m_lighting.Sunlight());
        m_house->SetTransform({10.0f, -3.477088f, 25.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f});
        m_house2->SetTransform({0.0f, -3.477088f, 20.0f}, {0.0f, DirectX::XM_PIDIV4, 0.0f}, {1.0f, 1.0f, 1.0f});
        const auto& houseBounds = m_house->GetLocalBounds();
        const auto& house2Bounds = m_house2->GetLocalBounds();
        m_houseColliderOutline = std::make_unique<GGengine::BoxColliderOutline>(m_graphics, *m_house, houseBounds.center, houseBounds.halfSize);
        m_house2ColliderOutline = std::make_unique<GGengine::BoxColliderOutline>(m_graphics, *m_house2, house2Bounds.center, house2Bounds.halfSize);
        m_hypercraftColliderOutline = std::make_unique<GGengine::SphereColliderOutline>(m_graphics, *m_hypercraft, craftRadius);
        m_plane = std::make_unique<GGengine::Plane>(m_graphics, 200.0f, L"Assets/Textures/ground.jpg");
        m_sky = std::make_unique<GGengine::Mesh>(m_graphics, L"Assets/Meshes/sphere_hq.obj",
                                                 L"Assets/Textures/sky.jpg", D3D11_CULL_NONE, m_lighting.UnlitSky());
        m_sky->SetTransform({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {400.0f, 400.0f, 400.0f});
        m_graphics.SetProjection(DirectX::XMMatrixPerspectiveLH(1.0f, 3.0f / 4.0f, 0.5f, 500.0f));
        m_lastFrameTime = std::chrono::steady_clock::now();
    }

    VOID Game::DoFrame()
    {
        const auto now = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(now - m_lastFrameTime).count();
        m_lastFrameTime = now;
        if (dt > 0.1f)
            dt = 0.1f;
    static float elapsed = 0.0f;
    static unsigned int frames = 0;

    elapsed += dt;
    ++frames;

    if (elapsed >= 1.0f)
    {
        const float fps = frames / elapsed;
        const std::string message = "FPS: " + std::to_string(fps) + "\n";
        OutputDebugStringA(message.c_str());

        elapsed = 0.0f;
        frames = 0;
    }
        const bool escapeKeyDown = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
        if (escapeKeyDown && !m_escapeKeyWasDown)
        {
            if (m_menu->IsVisible())
                m_menu->HandleEscape();
            else
                m_menu->Show();
        }
        m_escapeKeyWasDown = escapeKeyDown;

        if (!m_menu->IsVisible())
        {
            m_camera->Update(dt);
            auto position = m_camera->GetPosition();
            const auto& houseBounds = m_house->GetLocalBounds();
            const auto& house2Bounds = m_house2->GetLocalBounds();
            GGengine::ResolveSphereBoxCollision(position, cameraRadius, houseBounds.center, houseBounds.halfSize,
                                                m_house->GetTransformXM());
            GGengine::ResolveSphereBoxCollision(position, cameraRadius, house2Bounds.center, house2Bounds.halfSize,
                                                m_house2->GetTransformXM());
            GGengine::ResolveSphereGroundCollision(position, cameraRadius,
                                                  m_plane->GetHeight(), m_plane->GetHalfSize());
            GGengine::ResolveSphereGroundCollision(position, cameraRadius,
                                                  m_plane->GetHeight(), m_plane->GetHalfSize());
            m_camera->SetPosition(position);
        }
        // Following the hypercraft
        // m_hypercraft->SetPose(m_camera->GetPosition(), m_camera->GetPitch(), m_camera->GetYaw());
        // m_camera->Follow(m_hypercraft->GetPosition(), m_hypercraft->GetYaw());
        m_graphics.SetView(m_camera->GetViewMatrix());
        m_graphics.ClearBuffer(0.35f, 0.65f, 0.95f);

        // for (auto &b : m_boxes)
        // {
        //     b->Update(dt);
        //     b->Draw(m_graphics);
        // }
        m_hypercraft->Draw(m_graphics);
        m_sky->Draw(m_graphics);
        m_plane->Draw(m_graphics);
        m_house->Draw(m_graphics);
        m_house->DrawWireframe(m_graphics);
        m_house2->Draw(m_graphics);
        m_house2->DrawWireframe(m_graphics);
        m_houseColliderOutline->Draw(m_graphics);
        m_house2ColliderOutline->Draw(m_graphics);
        m_hypercraftColliderOutline->Draw(m_graphics);
        m_graphics.EndFrame();
    }

    BOOL Game::ProcessMenuMessage(MSG& message) const noexcept
    {
        return m_menu && m_menu->ProcessMessage(message);
    }
} // namespace App