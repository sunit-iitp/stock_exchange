#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <type_traits>
#include <string_view>

namespace exchange::core{
    using Price = std::int64_t; //  in this way I can safely work with 0.1 , 0.2 or such fractional numbers...they will be scaled up later
    using quantity = std::uint32_t;
    // we cannot have negative shares
    using orderID = std::uint64_t;
    using sequencenumber = std::uint64_t;
    // start from 1:08:59 in the video
}


