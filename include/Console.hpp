#pragma once
// Tiny ANSI-escape helper. Colors can be disabled (--no-color or NO_COLOR env).

#include <string>
#include <string_view>

#include "Types.hpp"

namespace ttt::console {

namespace ansi {
inline constexpr std::string_view kReset = "\033[0m";
inline constexpr std::string_view kBold = "\033[1m";
inline constexpr std::string_view kDim = "\033[2m";
inline constexpr std::string_view kRed = "\033[91m";
inline constexpr std::string_view kGreen = "\033[92m";
inline constexpr std::string_view kYellow = "\033[93m";
inline constexpr std::string_view kBlue = "\033[94m";
inline constexpr std::string_view kCyan = "\033[96m";
inline constexpr std::string_view kWinHighlight = "\033[1;30;102m";  // bold black on green
}  // namespace ansi

[[nodiscard]] inline bool& colorFlag() noexcept {
    static bool enabled = true;
    return enabled;
}
inline void setColorEnabled(bool enabled) noexcept { colorFlag() = enabled; }
[[nodiscard]] inline bool colorEnabled() noexcept { return colorFlag(); }

[[nodiscard]] inline std::string paint(std::string_view text, std::string_view code) {
    if (!colorEnabled()) {
        return std::string(text);
    }
    std::string s;
    s.reserve(text.size() + code.size() + ansi::kReset.size());
    s.append(code).append(text).append(ansi::kReset);
    return s;
}

[[nodiscard]] inline std::string bold(std::string_view t) { return paint(t, ansi::kBold); }
[[nodiscard]] inline std::string dim(std::string_view t) { return paint(t, ansi::kDim); }
[[nodiscard]] inline std::string error(std::string_view t) { return paint(t, ansi::kRed); }
[[nodiscard]] inline std::string success(std::string_view t) { return paint(t, ansi::kGreen); }
[[nodiscard]] inline std::string accent(std::string_view t) { return paint(t, ansi::kYellow); }

/// X in red, O in blue.
[[nodiscard]] inline std::string symbol(Symbol s) {
    const char c[2] = {toChar(s), '\0'};
    return paint(c, s == Symbol::X ? ansi::kRed : ansi::kBlue);
}

}  // namespace ttt::console
