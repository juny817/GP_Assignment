#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif // !NOMINMAX

#include <dinput.h>

namespace Input {
    constexpr int DEVICE_BUFFER_SIZE = 4;
    extern BYTE diKeys[256];
    extern DIMOUSESTATE mouseState;
    extern float mousePosX;
    extern float mousePosY;

    bool Init();
    void Update();
    void ShutDown();
    void AcquireDevices();
    void UnacquireDevices();

    inline bool KEYDOWN(const BYTE* state, int key) {
        return (state[key] & 0x80) != 0;
    }

    inline bool MOUSEDOWN(const DIMOUSESTATE& state, int key) {
        return (state.rgbButtons[key] & 0x80) != 0;
    }
}