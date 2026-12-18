#pragma once

#include "SettingsHandler.h"

namespace App
{
    class GameMenu
    {
    public:
        GameMenu(HWND owner, SettingsHandler& settings);
        ~GameMenu();

        GameMenu(const GameMenu&) = delete;
        GameMenu& operator=(const GameMenu&) = delete;

        void Show();
        void HandleEscape() noexcept;
        bool IsVisible() const noexcept;
        bool ProcessMessage(MSG& message) const noexcept;

    private:
        enum class Page
        {
            Main,
            Settings
        };

        enum ControlId
        {
            ResumeButton = 1001,
            SettingsButton = 1002,
            QuitButton = 1003,
            AntiAliasingCheckBox = 2001,
            BackButton = 2002,
            VSyncCheckBox = 2003,
            CollisionCheckBox = 2004,
            ColliderOutlinesCheckBox = 2005,
            WeatherComboBox = 2006,
            RainCheckBox = 2007
        };

        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
        LRESULT HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
        void CreateControls();
        void ShowPage(Page page) noexcept;
        void Hide() noexcept;

        HWND m_owner;
        HWND m_window = nullptr;
        HWND m_mainTitle = nullptr;
        HWND m_resumeButton = nullptr;
        HWND m_settingsButton = nullptr;
        HWND m_quitButton = nullptr;
        HWND m_settingsTitle = nullptr;
        HWND m_antiAliasingCheckBox = nullptr;
        HWND m_vSyncCheckBox = nullptr;
        HWND m_collisionCheckBox = nullptr;
        HWND m_colliderOutlinesCheckBox = nullptr;
        HWND m_rainCheckBox = nullptr;
        HWND m_weatherLabel = nullptr;
        HWND m_weatherComboBox = nullptr;
        HWND m_settingsStatus = nullptr;
        HWND m_backButton = nullptr;
        SettingsHandler& m_settings;
        Page m_page = Page::Main;
    };
}