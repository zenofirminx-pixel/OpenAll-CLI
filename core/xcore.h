#pragma once
#include <string>
#include "PerformanceProfile.h"
namespace xemu{enum class Button{Up,Down,Left,Right,Triangle,Circle,Cross,Square,L,R,Start,Select};class Core{public:bool LoadGame(const std::string&);void Start();void Pause();void Resume();void Stop();bool SaveState(int);bool LoadState(int);void SetButton(Button,bool);void SetAnalog(float,float);void ApplySettings(const Settings&);Settings settings;private:std::string game_;bool running_=false;};}
