#include "xcore.h"
#include <iostream>
int main(){xemu::Core c;c.ApplySettings(xemu::Preset(xemu::Profile::PuissanceMax));std::cout<<(c.LoadGame("game.iso")?"OK core C++ compile et charge ISO":"FAIL")<<" x"<<c.settings.resolutionScale<<std::endl;return 0;}
