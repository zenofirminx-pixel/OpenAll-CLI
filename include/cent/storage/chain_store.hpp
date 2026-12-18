#pragma once
#include "cent/core/types.hpp"
#include <filesystem>
#include <vector>
namespace cent {
class ChainStore {
public:
    explicit ChainStore(std::filesystem::path directory);
    bool initialize(std::string& error);
    bool load(std::vector<Block>& chain, std::string& error) const;
    bool append(const Block& block, std::string& error) const;
    const std::filesystem::path& directory() const { return directory_; }
private:
    std::filesystem::path directory_;
    std::filesystem::path file_;
};
}
