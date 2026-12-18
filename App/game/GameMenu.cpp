#include "GameMenu.h"

#include <stdexcept>

namespace
{
    constexpr wchar_t MenuWindowClass[] = L"GameEnginePauseMenu";
    constexpr int MenuWidth = 390;
    constexpr int MenuHeight = 470;
}

namespace App
{
    GameMenu::GameMenu(HWND owner, SettingsHandler& settings)
        : m_owner(owner), m_settings(settings)
    {
        HINSTANCE instance = GetModuleHandleW(nullptr);
        WNDCLASSW windowClass = {};
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = instance;
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
        windowClass.lpszClassName = MenuWindowClass;

        if (!RegisterClassW(&windowClass) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            throw std::runtime_error("Failed to register pause menu window class");

        m_window = CreateWindowExW(
            WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT,
            MenuWindowClass,
            L"Game Menu",
            WS_CAPTION | WS_SYSMENU,
            CW_USEDEFAULT, CW_USEDEFAULT, MenuWidth, MenuHeight,
            m_owner, nullptr, instance, this);
        if (!m_window)
            throw std::runtime_error("Failed to create pause menu window");

        RECT ownerRect = {};
        GetWindowRect(m_owner, &ownerRect);
        const int x = ownerRect.left + ((ownerRect.right - ownerRect.left) - MenuWidth) / 2;
        const int y = ownerRect.top + ((ownerRect.bottom - ownerRect.top) - MenuHeight) / 2;
        SetWindowPos(m_window, HWND_TOP, x, y, MenuWidth, MenuHeight, SWP_NOACTIVATE);
        CreateControls();
        ShowPage(Page::Main);
    }

    GameMenu::~GameMenu()
    {
        if (m_window)
            DestroyWindow(m_window);
    }

    void GameMenu::CreateControls()
    {
        const DWORD childStyle = WS_CHILD | WS_TABSTOP;
        const auto makeControl = [&](const wchar_t* className, const wchar_t* text,
                                     DWORD style, int x, int y, int width, int height,
                                     int controlId) -> HWND
        {
            HWND control = CreateWindowExW(
                0, className, text, childStyle | style,
                x, y, width, height, m_window,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(controlId)),
                GetModuleHandleW(nullptr), nullptr);
            if (control)
            {
                SendMessageW(control, WM_SETFONT,
                             reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);
            }
            return control;
        };

        m_mainTitle = makeControl(L"STATIC", L"Paused", SS_CENTER, 30, 22, 330, 32, 0);
        m_resumeButton = makeControl(L"BUTTON", L"Resume", BS_DEFPUSHBUTTON, 85, 72, 220, 34, ResumeButton);
        m_settingsButton = makeControl(L"BUTTON", L"Settings", BS_PUSHBUTTON, 85, 116, 220, 34, SettingsButton);
        m_quitButton = makeControl(L"BUTTON", L"Quit", BS_PUSHBUTTON, 85, 160, 220, 34, QuitButton);

        m_settingsTitle = makeControl(L"STATIC", L"Settings", SS_CENTER, 30, 22, 330, 32, 0);
        m_antiAliasingCheckBox = makeControl(
            L"BUTTON", L"4x Multisample Anti-Aliasing", BS_AUTOCHECKBOX,
            55, 82, 280, 30, AntiAliasingCheckBox);
        m_vSyncCheckBox = makeControl(
            L"BUTTON", L"Vertical Sync (VSync)", BS_AUTOCHECKBOX,
            55, 112, 280, 30, VSyncCheckBox);
        m_collisionCheckBox = makeControl(
            L"BUTTON", L"Collision detection", BS_AUTOCHECKBOX,
            55, 142, 280, 30, CollisionCheckBox);
        m_colliderOutlinesCheckBox = makeControl(
            L"BUTTON", L"Show collider outlines", BS_AUTOCHECKBOX,
            55, 172, 280, 30, ColliderOutlinesCheckBox);
        m_weatherLabel = makeControl(L"STATIC", L"Weather", SS_LEFT, 55, 207, 70, 28, 0);
        m_weatherComboBox = makeControl(
            L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
            130, 205, 205, 100, WeatherComboBox);
        SendMessageW(m_weatherComboBox, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Clear"));
        SendMessageW(m_weatherComboBox, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Misty"));
        SendMessageW(m_weatherComboBox, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Dense fog"));
        m_rainCheckBox = makeControl(
            L"BUTTON", L"Rain", BS_AUTOCHECKBOX,
            55, 318, 280, 30, RainCheckBox);
        m_settingsStatus = makeControl(L"STATIC", L"Changes apply immediately.", SS_LEFT, 55, 355, 280, 25, 0);
        m_backButton = makeControl(L"BUTTON", L"Back", BS_DEFPUSHBUTTON, 85, 389, 220, 34, BackButton);

        if (!m_mainTitle || !m_resumeButton || !m_settingsButton || !m_quitButton ||
            !m_settingsTitle || !m_antiAliasingCheckBox || !m_vSyncCheckBox || !m_collisionCheckBox ||
            !m_colliderOutlinesCheckBox || !m_weatherLabel || !m_weatherComboBox || !m_rainCheckBox ||
            !m_settingsStatus || !m_backButton)
        {
            throw std::runtime_error("Failed to create pause menu controls");
        }
    }

    void GameMenu::Show()
    {
        ShowPage(Page::Main);
        ShowWindow(m_window, SW_SHOW);
        SetForegroundWindow(m_window);
        SetFocus(m_resumeButton);
    }

    void GameMenu::HandleEscape() noexcept
    {
        if (!IsVisible())
            return;

        if (m_page == Page::Settings)
            ShowPage(Page::Main);
        else
            Hide();
    }

    bool GameMenu::IsVisible() const noexcept
    {
        return m_window && IsWindowVisible(m_window);
    }

    bool GameMenu::ProcessMessage(MSG& message) const noexcept
    {
        return IsVisible() && IsDialogMessageW(m_window, &message) != FALSE;
    }

    void GameMenu::ShowPage(Page page) noexcept
    {
        m_page = page;
        const bool showMain = page == Page::Main;
        ShowWindow(m_mainTitle, showMain ? SW_SHOW : SW_HIDE);
        ShowWindow(m_resumeButton, showMain ? SW_SHOW : SW_HIDE);
        ShowWindow(m_settingsButton, showMain ? SW_SHOW : SW_HIDE);
        ShowWindow(m_quitButton, showMain ? SW_SHOW : SW_HIDE);
        ShowWindow(m_settingsTitle, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_antiAliasingCheckBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_vSyncCheckBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_collisionCheckBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_colliderOutlinesCheckBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_weatherLabel, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_weatherComboBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_rainCheckBox, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_settingsStatus, showMain ? SW_HIDE : SW_SHOW);
        ShowWindow(m_backButton, showMain ? SW_HIDE : SW_SHOW);

        if (!showMain)
        {
            const bool supported = m_settings.IsAntiAliasingSupported();
            SendMessageW(m_antiAliasingCheckBox, BM_SETCHECK,
                         m_settings.IsAntiAliasingEnabled() ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(m_vSyncCheckBox, BM_SETCHECK,
                         m_settings.IsVSyncEnabled() ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(m_collisionCheckBox, BM_SETCHECK,
                         m_settings.IsCollisionEnabled() ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(m_colliderOutlinesCheckBox, BM_SETCHECK,
                         m_settings.AreColliderOutlinesVisible() ? BST_CHECKED : BST_UNCHECKED, 0);
            SendMessageW(m_weatherComboBox, CB_SETCURSEL,
                         static_cast<WPARAM>(m_settings.GetWeather()), 0);
            SendMessageW(m_rainCheckBox, BM_SETCHECK,
                         m_settings.IsRainEnabled() ? BST_CHECKED : BST_UNCHECKED, 0);
            EnableWindow(m_antiAliasingCheckBox, supported);
            SetWindowTextW(m_settingsStatus, supported
                ? L"Changes apply immediately."
                : L"4x MSAA is not supported on this device.");
            SetFocus(supported ? m_antiAliasingCheckBox : m_vSyncCheckBox);
        }
    }

    void GameMenu::Hide() noexcept
    {
        ShowWindow(m_window, SW_HIDE);
        SetForegroundWindow(m_owner);
    }

    LRESULT CALLBACK GameMenu::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        GameMenu* menu = reinterpret_cast<GameMenu*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (message == WM_NCCREATE)
        {
            const auto createData = reinterpret_cast<CREATESTRUCTW*>(lParam);
            menu = static_cast<GameMenu*>(createData->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(menu));
            menu->m_window = hwnd;
        }

        return menu ? menu->HandleMessage(hwnd, message, wParam, lParam)
                    : DefWindowProcW(hwnd, message, wParam, lParam);
    }

    LRESULT GameMenu::HandleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        if (message == WM_COMMAND)
        {
            switch (LOWORD(wParam))
            {
            case ResumeButton:
                Hide();
                return 0;
            case SettingsButton:
                ShowPage(Page::Settings);
                return 0;
            case QuitButton:
                PostMessageW(m_owner, WM_CLOSE, 0, 0);
                return 0;
            case BackButton:
                ShowPage(Page::Main);
                SetFocus(m_settingsButton);
                return 0;
            case AntiAliasingCheckBox:
            {
                const bool enabled = SendMessageW(m_antiAliasingCheckBox, BM_GETCHECK, 0, 0) == BST_CHECKED;
                if (!m_settings.SetAntiAliasingEnabled(enabled))
                    ShowPage(Page::Settings);
                return 0;
            }
            case VSyncCheckBox:
            {
                const bool enabled = SendMessageW(m_vSyncCheckBox, BM_GETCHECK, 0, 0) == BST_CHECKED;
                m_settings.SetVSyncEnabled(enabled);
                return 0;
            }
            case CollisionCheckBox:
                m_settings.SetCollisionEnabled(
                    SendMessageW(m_collisionCheckBox, BM_GETCHECK, 0, 0) == BST_CHECKED);
                return 0;
            case ColliderOutlinesCheckBox:
                m_settings.SetColliderOutlinesVisible(
                    SendMessageW(m_colliderOutlinesCheckBox, BM_GETCHECK, 0, 0) == BST_CHECKED);
                return 0;
            case WeatherComboBox:
            {
                if (HIWORD(wParam) != CBN_SELCHANGE)
                    return 0;
                const LRESULT selection = SendMessageW(m_weatherComboBox, CB_GETCURSEL, 0, 0);
                if (selection != CB_ERR && selection <= static_cast<LRESULT>(GGengine::FogWeather::DenseFog))
                    m_settings.SetWeather(static_cast<GGengine::FogWeather>(selection));
                return 0;
            }
            case RainCheckBox:
                m_settings.SetRainEnabled(
                    SendMessageW(m_rainCheckBox, BM_GETCHECK, 0, 0) == BST_CHECKED);
                return 0;
            }
        }
        else if (message == WM_CLOSE)
        {
            Hide();
            return 0;
        }

        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}