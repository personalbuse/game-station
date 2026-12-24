// GPL-3.0-only. Headless adaptation of Gopher64 v1.2.6 parallel-rdp/interface.cpp.
#include "interface.hpp"
#include "rdp_device.hpp"
#include "rdram_tracker.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <vector>

using namespace Vulkan;
static uint32_t be32(uint32_t value) {
    if constexpr (std::endian::native == std::endian::little)
        return __builtin_bswap32(value);
    return value;
}
