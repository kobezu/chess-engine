#include <string_view>
#include <cctype>

#include "uci.hpp"
#include "chessgame.hpp"
#include "types.hpp"

bool Uci::isValidFEN(std::string_view fenStr) {
  int row = 0;
  int col = 0;
  for (char c : fenStr) {
    if (c == ' ') break; // Space marks the end of piece placements
    if (c == '/') { // Next row
      row++;
      col = 0;
      if (row >= 8) return false;
    } else if (std::isdigit(c)) {
      col += c - '0'; // Skip empty squares
      if (col > 8) return false;
    } else { // TODO: check that the character is valid
      col++;
      if (col > 8) return false;
    }
  }
  // Should be at the last row and col at this point
  if (row != 7 || col != 8) return false;
  return true;
}

bool Uci::isValidMoveStr(std::string_view str) {
  if (str.length() != 4) return false;

  char letters[2] {str[0], str[2]};
  char numbers[2] {str[1], str[3]};
  
  for (int i = 0; i < 2; ++i) {
    if (letters[i] < 'a' || letters[i] > 'h') return false;
    if (numbers[i] < '0' || numbers[i] > '8') return false;
  }

  return true;
};

bool Uci::setPieces(ChessGame* game, std::string_view fenStr) {
  if (!isValidFEN(fenStr)) return false;
  int row = 7; // Invert because FEN string starts from row h 
  int col = 0;
  for (char c : fenStr) {
    if (c == ' ') break;
    if (c == '/') {
      row--;
      col = 0;
    } else if (std::isdigit(c)) {
      col += c - '0';
    } else { // Create a piece matching the UCI symbol
      bool isWhite = std::isupper(c);
      auto piece = pieceFromUCI(c);
      
      if (!piece) { return false; }

      game->setPiece(piece.value(), isWhite, col, row);
      col++;
    }
  }
  return true;
}

std::optional<Piece::Type> Uci::pieceFromUCI(char symbol) {
  switch (std::toupper(symbol)) {
    case 'K': return Piece::king;
    case 'Q': return Piece::queen;
    case 'R': return Piece::rook;
    case 'B': return Piece::bishop;
    case 'N': return Piece::knight;
    case 'P': return Piece::pawn;
    default: return {};
  }
}