#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  frequencyHz = 0,
  amount = 1,
  harmonicBalance = 2,
  mix = 3,
  outputDb = 4,
  monoBass = 5,
  bypass = 6,
  paramCount = 7
};
inline constexpr std::array<const char*, paramCount> paramIds{"frequencyHz", "amount", "harmonicBalance", "mix", "outputDb", "monoBass", "bypass"};
}
