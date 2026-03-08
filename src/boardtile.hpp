#ifndef CHESS_ENGINE_SRC_BOARDTILE_HPP
#define CHESS_ENGINE_SRC_BOARDTILE_HPP

#include <memory>

#include "raylib-cpp.hpp"
#include "chesspiece.hpp"

struct BoardTile {
  RRectangle rectangle{};
  std::unique_ptr<ChessPiece> piece{};

  // Render the piece in this board tile (if there is one)
  void Draw() {
    if (piece) {
      piece.get()->Draw(rectangle);
    }
  }
};

#endif