#pragma once
#include <cstddef>
#include <cstring>
#include <algorithm>
struct TestESP {
  size_t largest;
  size_t getMaxFreeBlockSize() const { return largest; }
};
inline TestESP ESP{};
