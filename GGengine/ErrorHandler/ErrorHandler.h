#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H
#include <Windows.h>
#include <string>
#include <comdef.h>
#include <sstream>

#define CHECK_HRESULT(hr, errorMessage)                                        \
    if (FAILED(hr))                                                            \
    {                                                                          \
        _com_error err(hr);                                                    \
        std::wostringstream ss;                                                \
        ss << errorMessage << L"\nHRESULT CODE: 0x" << std::hex << hr << L"\n" \
           << err.ErrorMessage();                                              \
        MessageBox(nullptr, ss.str().c_str(), L"Error", MB_OK | MB_ICONERROR); \
    }

#endif // ERRORHANDLER_H