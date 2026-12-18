#include "PerformanceProfile.h"
namespace xemu{Settings Preset(Profile p){Settings s;s.profile=p;if(p==Profile::CompatibiliteMax){s.resolutionScale=2;s.fastMemory=false;}if(p==Profile::Batterie){s.resolutionScale=2;s.targetFps=30;}return s;}}
