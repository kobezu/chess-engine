#ifndef CHESS_ENGINE_SRC_GUI_TEXTURES_HPP
#define CHESS_ENGINE_SRC_GUI_TEXTURES_HPP

#include <string>

#include "raylib-cpp.hpp"
#include "types.hpp"

struct PieceTexture {
  RRectangle rectangle {};
  RTexture2D texture {};

  PieceTexture(const std::string& imgPath) 
    : texture { imgPath }
  {
    rectangle = { {0.0f, 0.0f}, texture.GetSize() };
  }
};

void loadPieceTextures();
const PieceTexture* getPieceTexture(Piece::Type piece, bool isWhite);

#endif