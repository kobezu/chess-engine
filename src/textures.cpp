#include <string>
#include <array>
#include <map>

#include "textures.hpp"
#include "piece.hpp"

using namespace std::string_literals;

namespace {
  const std::map<Piece, std::string_view> pieceNames = {
    { Piece::king, "king" }, 
    { Piece::queen, "queen" }, 
    { Piece::rook, "rook" },
    { Piece::bishop, "bishop" },
    { Piece::knight, "knight" },
    { Piece::pawn, "pawn" }
  };

  std::map<Piece, PieceTexture> whitePieces {};
  std::map<Piece, PieceTexture> blackPieces {};
  
  // Path for the piece image file
  const std::string imgPath(std::string_view name, bool isWhite) {
    return "../resources/pieces/"s + (isWhite ? "white-" : "black-") + std::string(name) + ".png";
  }
}

void loadPieceTextures() {
  for (auto [piece, name] : pieceNames) {
    whitePieces.emplace( piece, imgPath(name, true));
    blackPieces.emplace( piece, imgPath(name, false));
  }
};

const PieceTexture* getPieceTexture(Piece piece, bool isWhite) {
  if (isWhite) {
    return &whitePieces.at(piece);
  } else {
    return &blackPieces.at(piece);
  }
};