#include "cent/consensus/economics.hpp"
namespace cent {
Amount block_subsidy(std::uint64_t height) {
    const auto halvings = height / HALVING_INTERVAL;
    if (halvings >= 63) return 0;
    return INITIAL_SUBSIDY >> halvings;
}
}
