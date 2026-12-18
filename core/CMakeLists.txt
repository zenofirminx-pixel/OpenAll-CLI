add_library(xcore STATIC xcore.cpp PerformanceProfile.cpp)
target_include_directories(xcore PUBLIC .)
target_compile_features(xcore PUBLIC cxx_std_17)
