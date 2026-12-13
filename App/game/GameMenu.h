#pragma once

#include "Graphics.h"

namespace App
{
    class GameMenu
    {
    public:
        GameMenu(HWND owner, GGengine::Graphics& graphics);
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
            VSyncCheckBox = 2003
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
        HWND m_settingsStatus = nullptr;
        HWND m_backButton = nullptr;
        GGengine::Graphics& m_graphics;
        Page m_page = Page::Main;
    };
}