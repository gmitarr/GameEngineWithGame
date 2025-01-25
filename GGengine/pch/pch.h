#pragma once 

#include <windows.h>
#include <string>


#ifdef WIN32 //if macro is given by windows represents that we are running on a Windows architecture include all files below (or do other shenanigans)
#include <Windows.h>
#endif

#include <string>
#include <iostream>
#include <list>

//needed for std::unique_ptr for graphics object
#include <memory>

// PRIVATE INCLUDES


#ifdef BUILD_DLL
    #define GGENGINE_API __declspec(dllexport)
#else
    #define GGENGINE_API __declspec(dllimport)
#endif