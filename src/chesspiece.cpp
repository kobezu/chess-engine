#include <string>

#include "chesspiece.hpp"
#include "piece.hpp"
#include "textures.hpp"

ChessPiece::ChessPiece(Piece piece, bool isWhite, RRectangle tile) 
  : isWhite_{isWhite}
  , piece_{piece}
  , texture_{ getPieceTexture(piece, isWhite) }
  , tile_{tile}
{}