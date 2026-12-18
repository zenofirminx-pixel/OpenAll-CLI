#include "xcore.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
static void writeFile(const std::filesystem::path &p, const char *bytes, std::size_t n) {
    std::ofstream f(p, std::ios::binary); f.write(bytes, static_cast<std::streamsize>(n));
}
int main() {
    xemu::Core core;
    core.ApplySettings(xemu::Preset(xemu::Profile::CompatibiliteMax));
    assert(core.settings.resolutionScale == 2);
    assert(!core.LoadGame("missing.iso"));
    const auto dir = std::filesystem::temp_directory_path();
    const auto good = dir / "xemu-test.cso";
    const auto bad = dir / "xemu-test-bad.cso";
    const auto unknown = dir / "xemu-test.bin";
    writeFile(good, "CISO", 4);
    writeFile(bad, "NOPE", 4);
    writeFile(unknown, "DATA", 4);
    assert(core.LoadGame(good.string()));
    assert(core.status() == xemu::CoreStatus::GameSelected);
    core.Start();
    assert(core.status() == xemu::CoreStatus::GameSelected);
    assert(!core.SaveState(0));
    assert(!core.LoadGame(bad.string()));
    assert(!core.LoadGame(unknown.string()));
    std::filesystem::remove(good);
    std::filesystem::remove(bad);
    std::filesystem::remove(unknown);
    std::cout << "X-Emulateur core validation tests: OK\n";
}
