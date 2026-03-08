#ifndef CHESS_ENGINE_SRC_CHESSPIECE_HPP
#define CHESS_ENGINE_SRC_CHESSPIECE_HPP

#include <string>
#include <memory>

#include "raylib-cpp.hpp"
#include "textures.hpp"
#include "piece.hpp"

class ChessPiece {
public:
  ChessPiece(Piece piece, bool isWhite, RRectangle tile);

  void Draw(RRectangle tile) {
    texture_->texture.Draw(texture_->rectangle, tile);
  }

private:
  const bool isWhite_;
  const Piece piece_;

  const PieceTexture* texture_;
  RRectangle tile_; // The tile i.e. the Rectangle the piece is in currently
};

#endif