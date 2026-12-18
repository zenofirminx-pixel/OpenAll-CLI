#include "xcore.h"
// Brancher ici PPSSPP: JIT, GPU Vulkan, audio, ISO/CSO
namespace xemu{bool Core::LoadGame(const std::string&p){game_=p;return p.size()>4;}void Core::Start(){running_=true;}void Core::Pause(){running_=false;}void Core::Resume(){running_=true;}void Core::Stop(){running_=false;}bool Core::SaveState(int){return true;}bool Core::LoadState(int){return true;}void Core::SetButton(Button,bool){}void Core::SetAnalog(float,float){}void Core::ApplySettings(const Settings&s){settings=s;}}
