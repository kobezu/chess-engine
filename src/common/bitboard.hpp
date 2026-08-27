#ifndef CHESS_ENGINE_SRC_COMMON_BITBOARD_HPP
#define CHESS_ENGINE_SRC_COMMON_BITBOARD_HPP

#include <bitset>
#include <bit>
#include <iostream>

using Bitboard = unsigned long;
using BBindex = int;

namespace BB {
  inline void set(Bitboard& bb, BBindex sq) {
    bb |= (1ULL << sq);
  }

  inline void flip(Bitboard& bb, BBindex sq) {
    bb ^= (1ULL << sq);
  }

  inline bool test(Bitboard bb, BBindex sq) {
    return bb & (1ULL << sq);
  }

  // Returns index of the first true bit in given bitboard
  inline BBindex firstSq(Bitboard bb) {
    return std::__countr_zero(bb);
  }

  inline std::bitset<64> toBitset(Bitboard bb) {
    return std::bitset<64>(bb);
  }

  inline void print(Bitboard bb) {
    for (int rank = 7; rank >= 0; --rank) {
      std::cout << rank + 1 << "  ";
      for (int file = 0; file < 8; ++file) {
        int sq = rank * 8 + file;
        std::cout << ((bb >> sq) & 1ULL) << " ";
      }
      std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
  }
}

#endif