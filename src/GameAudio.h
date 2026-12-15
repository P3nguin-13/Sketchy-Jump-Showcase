#pragma once
#include "raylib.h"
#include <array>
#include <string>

// One audio owner for all scenes; main initializes and shuts it down.
class GameAudio
{
public:
    enum Effect { Click, Dash, HighScore, Jump, Landing, Pickup, PowerUp, Shoes, Walking, Count };
    static GameAudio& Get() { static GameAudio audio; return audio; }
    void Initialize()
    {
        if (initialized) return;
        initialized = true;
        InitAudioDevice();
        ready = IsAudioDeviceReady();
        if (!ready) { TraceLog(LOG_WARNING, "Audio unavailable: continuing silently"); return; }
        const char* files[Count] = {"click.wav","dash.wav","highscore.wav","jump.wav","landing.wav","pickupitem.wav","powerUp.wav","speedboost.wav","walkcycle.wav"};
        for (int i=0; i<Count; ++i)
        {
            const auto path = Path(std::string("Audio/Sounds/")+files[i]);
            if (FileExists(path.c_str())) sounds[i] = LoadSound(path.c_str());
            if (Valid(sounds[i])) SetSoundVolume(sounds[i], i==Walking ? 0.05f : 0.15f);
            else TraceLog(LOG_WARNING, "Sound unavailable: %s", path.c_str());
        }
        const auto path = Path("Audio/Music/menutheme.mp3");
        if (FileExists(path.c_str())) music = LoadMusicStream(path.c_str());
        if (ValidMusic()) { music.looping = true; SetMusicVolume(music,0.10f); }
        else TraceLog(LOG_WARNING, "Menu music unavailable: %s", path.c_str());
    }
    void Play(Effect effect)
    {
        if (ready && Valid(sounds[effect])) PlaySound(sounds[effect]);
    }
    void SetWalking(bool walking)
    {
        if (!ready || !Valid(sounds[Walking])) return;
        if (walking) { if (!IsSoundPlaying(sounds[Walking])) PlaySound(sounds[Walking]); }
        else StopSound(sounds[Walking]);
    }
    void MenuMusic(bool enabled)
    {
        if (enabled==menuMusic) return;
        menuMusic=enabled;
        if (!ready || !ValidMusic()) return;
        if (enabled) PlayMusicStream(music);
        else StopMusicStream(music);
    }
    void Update() { if (ready && menuMusic && ValidMusic()) UpdateMusicStream(music); }
    void Shutdown()
    {
        if (ready)
        {
            for (auto& sound:sounds) { if (Valid(sound)) UnloadSound(sound); sound={}; }
            if (ValidMusic()) UnloadMusicStream(music);
            music={};
            CloseAudioDevice();
        }
        ready=false; initialized=false; menuMusic=false;
    }
private:
    std::array<Sound,Count> sounds = {};
    Music music = {};
    bool ready=false, initialized=false, menuMusic=false;
    GameAudio() = default;
    GameAudio(const GameAudio&) = delete;
    GameAudio& operator=(const GameAudio&) = delete;
    static bool Valid(Sound sound) { return sound.frameCount>0 && sound.stream.buffer!=nullptr; }
    bool ValidMusic() const { return music.frameCount>0 && music.stream.buffer!=nullptr; }
    static std::string Path(const std::string& relative)
    {
        const std::string besideExe=std::string(GetApplicationDirectory())+relative;
        if (FileExists(besideExe.c_str())) return besideExe;
        return relative;
    }
};
