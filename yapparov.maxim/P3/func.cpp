#include "func.hpp"

namespace yapparov
{
  std::size_t numRow(const int *data, std::size_t str, std::size_t stb)
  {
    std::size_t best_row = 0;
    std::size_t best_len = 0;
    for (std::size_t i = 0; i < str; ++i)
    {
      std::size_t cur = 0;
      for (std::size_t j = 0; j < stb; ++j)
      {
        if (j > 0 && data[i * stb + j] == data[i * stb + j - 1])
        {
          ++cur;
        }
        else
        {
          cur = 1;
        }

        if (cur > best_len)
        {
          best_len = cur;
          best_row = i + 1;
        }
      }
    }
    return best_row;
  }
}
