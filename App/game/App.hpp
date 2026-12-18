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
#include "pch.h"
#include "IDrawable.h"
#include "Box.h"
#include "Hypercraft.h"
#include "Mesh.h"
#include "Camera.h"
#include "Plane.h"
#include "Rain.h"
#include "SceneLighting.h"
#include "GameMenu.h"
#include "SettingsHandler.h"
#include <chrono>

#ifdef BUILD_APP_DLL
    #define APP_API __declspec(dllexport)
#else
    #define APP_API __declspec(dllimport)
#endif

/* NAMESPACES *************************************************************************************/

/* CONSTANTS **************************************************************************************/

/* MACROS *****************************************************************************************/

/* TYPES ******************************************************************************************/

/* CLASSES ****************************************************************************************/


namespace App
{
    class APP_API Game
    {
        private:
        Window& m_window;
        GGengine::Graphics m_graphics;
        SceneLighting m_lighting;
        SettingsHandler m_settings;

        // Objects to be drawn
        std::unique_ptr<GGengine::Hypercraft> m_hypercraft;
        std::unique_ptr<GGengine::Mesh> m_house;
        std::unique_ptr<GGengine::Mesh> m_house2;
        std::unique_ptr<GGengine::IDrawable> m_houseColliderOutline;
        std::unique_ptr<GGengine::IDrawable> m_house2ColliderOutline;
        std::unique_ptr<GGengine::IDrawable> m_hypercraftColliderOutline;
        std::unique_ptr<GGengine::Plane> m_plane;
        std::unique_ptr<GGengine::Rain> m_rain;
        std::unique_ptr<GGengine::Mesh> m_sky;
        std::unique_ptr<GGengine::Camera> m_camera;
        std::vector<std::unique_ptr<GGengine::Box>> m_boxes;
        std::unique_ptr<GameMenu> m_menu;
        bool m_escapeKeyWasDown = false;
        std::chrono::steady_clock::time_point m_lastFrameTime{};

        public:
        explicit Game(Window& window)
            : m_window(window), m_graphics(window.GetHWND(), &window), m_settings(m_graphics) {}
        //~Game();

        VOID Start();
        VOID DoFrame();
        BOOL ProcessMenuMessage(MSG& message) const noexcept;

    };
}



/* PROTOTYPES *************************************************************************************/


