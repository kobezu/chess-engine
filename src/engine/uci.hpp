#ifndef CHESS_ENGINE_SRC_ENGINE_UCI_HPP
#define CHESS_ENGINE_SRC_ENGINE_UCI_HPP

#include <string_view>
#include <functional>
#include <optional>

#include "chessgame.hpp"
#include "types.hpp"

namespace Uci {
  constexpr std::string_view startpos { "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1" };

  bool isValidFEN(std::string_view fenStr);
  bool isValidMoveStr(std::string_view str);

  // Set up chess pieces in chess game instance according to the given FEN string
  bool setPieces(ChessGame* game, std::string_view fenStr = startpos);
  // Get piece type from UCI symbol
  std::optional<Piece::Type> pieceFromUCI(char symbol);
}

#endif