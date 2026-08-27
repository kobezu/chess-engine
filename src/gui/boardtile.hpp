#ifndef CHESS_ENGINE_SRC_GUI_BOARDTILE_HPP
#define CHESS_ENGINE_SRC_GUI_BOARDTILE_HPP

#include <string>
#include <optional>

#include "raylib-cpp.hpp"
#include "chesspiece.hpp"

struct BoardTile {
  RRectangle rectangle{};
  std::optional<ChessPiece> piece{};
  std::string coords{}; // In rank file notation e.g. "a1"

  // Render the piece in this board tile (if there is one)
  void Draw() {
    if (piece) {
      piece.value().Draw(rectangle);
    }
  }
};

#endif