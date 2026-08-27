#ifndef CHESS_ENGINE_SRC_COMMON_TYPES_HPP
#define CHESS_ENGINE_SRC_COMMON_TYPES_HPP

namespace Piece {
enum Type {
  king,
  queen,
  rook,
  bishop,
  knight,
  pawn,
  pieceMax
};
}

constexpr int boardDim { 8 };
constexpr int boardSize { boardDim * boardDim };

#endif