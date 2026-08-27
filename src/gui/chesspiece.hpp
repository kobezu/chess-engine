#ifndef CHESS_ENGINE_SRC_GUI_CHESSPIECE_HPP
#define CHESS_ENGINE_SRC_GUI_CHESSPIECE_HPP

#include <string>
#include <memory>

#include "raylib-cpp.hpp"
#include "textures.hpp"
#include "types.hpp"

struct ChessPiece {
  const Piece::Type type;
  const bool isWhite;

  void Draw(RRectangle tile) {
    auto* pieceTexture = getPieceTexture(type, isWhite);
    pieceTexture->texture.Draw(pieceTexture->rectangle, tile);
  }
};

#endif