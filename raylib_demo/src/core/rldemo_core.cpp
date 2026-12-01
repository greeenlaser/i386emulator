//Copyright(C) 2026 Lost Empire Entertainment
//This program comes with ABSOLUTELY NO WARRANTY.
//This is free software, and you are welcome to redistribute it under certain conditions.
//Read LICENSE.md for more information.

#include "raylib.h"

#ifdef PI
#undef PI //fix raylib PI conflict with math_utils version
#endif

#include "log_utils.hpp"

#include "hardware/i386_display.hpp"

#include "core/rldemo_core.hpp"

using KalaHeaders::KalaLog::Log;
using KalaHeaders::KalaLog::LogType;

using i386::Hardware::VirtualDisplay;

using KalaHeaders::KalaMath::vec2;

static bool isInitialized{};

static Texture2D displayTexture{};

namespace RaylibDemo::Core
{
    bool RaylibDemoCore::IsInitialized() { return isInitialized; }

    void RaylibDemoCore::Initialize()
    {
        if (isInitialized)
        {
            Log::Print(
                "Failed to initialize window because it is already initialized!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            return;
        }

        if (!VirtualDisplay::IsInitialized()) VirtualDisplay::Initialize();
        if (!VirtualDisplay::IsInitialized())
        {
            Log::Print(
                "Failed to initialize raylib window!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            return;
        }

        vec2 resolution = VirtualDisplay::GetResolution();
        u8 refreshRate = VirtualDisplay::GetRefreshRate();

        InitWindow(resolution.x, resolution.y, "i386 Virtual VirtualDisplay");
        if (!IsWindowReady())
        {
            Log::Print(
                "Failed to initialize raylib window!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            return;
        }

        //do not close window with esc key
        SetExitKey(KEY_NULL);

        SetTargetFPS(refreshRate);

        Image image{};
        image.data = ccast<u8*>(VirtualDisplay::GetPixelBuffer().data());
        image.width = scast<int>(resolution.x);
        image.height = scast<int>(resolution.y);
        image.mipmaps = 1;
        image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

        displayTexture = LoadTextureFromImage(image);

        isInitialized = true;

        Log::Print(
            "Initialized raylib window!",
            "RLDEMO_CORE",
            LogType::LOG_SUCCESS);
    }

    void RaylibDemoCore::Update()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to update window because it not initialized!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            return;
        }

        //wait until window is ready, then draw it
        if (!IsWindowReady())
        {
            Log::Print(
                "Shutting down raylib window because its window is no longer alive!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            Shutdown();

            return;
        }

        if (WindowShouldClose())
        {
            Log::Print(
                "Shutting down raylib window because user closed window.",
                "RLDEMO_CORE",
                LogType::LOG_INFO);

            RaylibDemoCore::Shutdown();
            return;
        }
        if (!VirtualDisplay::IsInitialized())
        {
            Log::Print(
                "Shutting down raylib window because emulator display was shut down!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            RaylibDemoCore::Shutdown();
            return;
        }

        UpdateTexture(
            displayTexture,
            VirtualDisplay::GetPixelBuffer().data());

        BeginDrawing();

        ClearBackground(BLACK);
        DrawTexture(
            displayTexture,
            0,
            0,
            WHITE);

        EndDrawing();
    }

    void RaylibDemoCore::Shutdown()
    {
        if (!isInitialized)
        {
            Log::Print(
                "Failed to shut down window because it not initialized!",
                "RLDEMO_CORE",
                LogType::LOG_WARNING);

            return;
        }

        if (IsWindowReady())
        {
            UnloadTexture(displayTexture);
            CloseWindow();
        }
        
        displayTexture = {};

        if (VirtualDisplay::IsInitialized()) VirtualDisplay::Shutdown();

        isInitialized = false;

        Log::Print(
            "Shut down raylib window!",
            "RLDEMO_CORE",
            LogType::LOG_SUCCESS);
    }
}