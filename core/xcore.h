#pragma once
#include <string>
#include <cstdint>
#include "PerformanceProfile.h"

namespace xemu {
enum class Button { Up, Down, Left, Right, Triangle, Circle, Cross, Square, L, R, Start, Select };
enum class CoreStatus { Empty, GameSelected, Running, Paused, Error };
struct GameInfo { std::string path; std::string format; std::uint64_t sizeBytes = 0; };

class Core {
public:
    bool LoadGame(const std::string &path);
    void Start();
    void Pause();
    void Resume();
    void Stop();
    bool SaveState(int slot);
    bool LoadState(int slot);
    void SetButton(Button button, bool pressed);
    void SetAnalog(float x, float y);
    void ApplySettings(const Settings &value);
    CoreStatus status() const { return status_; }
    const std::string &lastError() const { return lastError_; }
    const GameInfo &game() const { return game_; }
    Settings settings;
private:
    GameInfo game_;
    CoreStatus status_ = CoreStatus::Empty;
    std::string lastError_;
};
}
