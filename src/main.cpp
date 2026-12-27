#include "steppeguard/wave_parser.hpp"
#include <iostream>
#include <string_view>
int main() {
    constexpr std::string_view sample = "# Base wave\nINFANTRY 12 0.8 0\nDRONE 6 1.2 1\nARMOR 3 2.5 0\nEW 2 3.0 0\n";
    const auto spawns = steppeguard::parse_wave(sample);
    std::cout << "Parsed spawns: " << spawns.size() << '\n';
    return spawns.empty() ? 1 : 0;
}