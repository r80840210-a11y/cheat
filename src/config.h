#pragma once
struct Config {
    bool aimEnable=false; float aimFov=90.f; float aimSmooth=5.f;
    bool aimVisible=true; bool silentAim=false; bool triggerBot=false;
    bool esp=false; bool skeleton=false; bool chams=false;
    bool fullbright=false; bool noFlash=false;
    bool bhop=false; bool noRecoil=false; bool noSpread=false;
    bool infAmmo=false; bool speedhack=false; float speedVal=1.5f;
};
inline Config gCfg;
