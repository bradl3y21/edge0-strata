// include/strata/core/serving_knobs.hpp
//
// Local fork of Edge0-AI/Edge0 (branch local/serving-knobs).
//
// The vendor hardcodes a 20 s wait for the GPU to reach a layer in every verify
// window and in the decode loop. When experts stream from disk on a card that has
// barely any VRAM left, a window can legitimately take longer than that, and the
// engine then treats a merely slow step as a hang: it releases the GPU waits and
// ends the process mid-answer ("verify: timed out at layer N", #267).
//
// STRATA_VERIFY_TIMEOUT_S raises it. Clamped to 2..600 s; unset, unreadable or
// below the floor keeps the vendor's 20 s, so an engine built from this branch
// behaves exactly like upstream unless the knob is set.
#pragma once

#include <chrono>
#include <cstdlib>

namespace strata::core {

inline std::chrono::seconds gpu_wait_timeout() {
    static const std::chrono::seconds t = [] {
        const char* v = std::getenv("STRATA_VERIFY_TIMEOUT_S");
        int s = (v != nullptr && v[0] != '\0') ? std::atoi(v) : 0;
        if (s < 2) s = 20;          // unset, unreadable or below the floor: the vendor default
        if (s > 600) s = 600;
        return std::chrono::seconds(s);
    }();
    return t;
}

}  // namespace strata::core
