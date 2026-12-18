#pragma once
struct Config {
    bool aimEnable = false;
    float aimFov = 90.f;
    bool esp = false;
    bool chams = false;
    bool bhop = false;
    bool noRecoil = false;
};
inline Config gCfg;
