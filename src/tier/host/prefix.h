#pragma once

#include "seppia/tier.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ranges>
#include <span>

namespace seppia::tier {

inline bool is_superseded_by(std::span<const int32_t> existing,
                             std::span<const int32_t> incoming) noexcept {
    if (existing.size() > incoming.size()) return false;
    return std::equal(existing.begin(), existing.end(), incoming.begin());
}

template <class Slots>
std::optional<PrefixMatch> find_longest_prefix(Slots&& slots,
                                               std::span<const int32_t> prompt,
                                               int min_tokens, Location loc,
                                               bool allow_equal = false) noexcept {
    const std::size_t min_len = min_tokens > 0 ? static_cast<std::size_t>(min_tokens) : 0;
    const std::ranges::range_value_t<Slots>* best = nullptr;
    for (const auto& s : slots) {
        const auto& toks = s.meta->entry.tokens;
        if (toks.size() < min_len ||
            (allow_equal ? toks.size() > prompt.size() : toks.size() >= prompt.size())) {
            continue;
        }
        if (best && toks.size() <= best->meta->entry.tokens.size()) continue;
        if (std::equal(toks.begin(), toks.end(), prompt.begin())) {
            best = &s;
        }
    }
    if (!best) return std::nullopt;
    return PrefixMatch{best->id, static_cast<int>(best->meta->entry.tokens.size()), loc};
}

}  // namespace seppia::tier
