#include "xcore.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <array>

namespace xemu {
namespace {
std::string lowerExtension(const std::filesystem::path &p) {
    auto ext = p.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return ext;
}
}
bool Core::LoadGame(const std::string &path) {
    lastError_.clear();
    game_ = {};
    if (path.empty()) { lastError_ = "Aucun fichier sélectionné."; status_ = CoreStatus::Error; return false; }
    std::error_code ec;
    const std::filesystem::path file(path);
    if (!std::filesystem::is_regular_file(file, ec) || ec) {
        lastError_ = "Le fichier est introuvable ou inaccessible."; status_ = CoreStatus::Error; return false;
    }
    const auto size = std::filesystem::file_size(file, ec);
    if (ec || size < 4) { lastError_ = "Fichier trop petit ou illisible."; status_ = CoreStatus::Error; return false; }
    const auto ext = lowerExtension(file);
    if (ext != ".iso" && ext != ".cso" && ext != ".pbp") {
        lastError_ = "Format non pris en charge. Formats acceptés : ISO, CSO et PBP.";
        status_ = CoreStatus::Error; return false;
    }
    std::ifstream in(file, std::ios::binary);
    std::array<unsigned char, 4> header{};
    in.read(reinterpret_cast<char *>(header.data()), header.size());
    if (!in) { lastError_ = "Impossible de lire l'en-tête du fichier."; status_ = CoreStatus::Error; return false; }
    const bool cso = ext == ".cso" && header[0] == 'C' && header[1] == 'I' && header[2] == 'S' && header[3] == 'O';
    const bool pbp = ext == ".pbp" && header[0] == 0 && header[1] == 'P' && header[2] == 'B' && header[3] == 'P';
    // ISO has no universal magic at byte zero; accept only a readable .iso container.
    if (ext == ".cso" && !cso) { lastError_ = "En-tête CSO invalide."; status_ = CoreStatus::Error; return false; }
    if (ext == ".pbp" && !pbp) { lastError_ = "En-tête PBP invalide."; status_ = CoreStatus::Error; return false; }
    game_ = {file.string(), ext.substr(1), size};
    status_ = CoreStatus::GameSelected;
    return true;
}
void Core::Start() {
    lastError_ = "Moteur PSP non intégré : l'exécution du jeu est indisponible dans cette version.";
    status_ = game_.path.empty() ? CoreStatus::Error : CoreStatus::GameSelected;
}
void Core::Pause() { if (status_ == CoreStatus::Running) status_ = CoreStatus::Paused; }
void Core::Resume() { if (status_ == CoreStatus::Paused) Start(); }
void Core::Stop() { status_ = game_.path.empty() ? CoreStatus::Empty : CoreStatus::GameSelected; }
bool Core::SaveState(int) { lastError_ = "Sauvegardes d'état indisponibles sans moteur PPSSPP intégré."; return false; }
bool Core::LoadState(int) { lastError_ = "Chargement d'état indisponible sans moteur PPSSPP intégré."; return false; }
void Core::SetButton(Button, bool) {}
void Core::SetAnalog(float, float) {}
void Core::ApplySettings(const Settings &value) { settings = value; }
}
