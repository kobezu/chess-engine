#ifndef CHESSENGINE_SRC_ENGINE_CHESSGAME_HPP
#define CHESSENGINE_SRC_ENGINE_CHESSGAME_HPP

#include <map>
#include <array>
#include <bitset>
#include <optional>

#include "types.hpp"
#include "bitboard.hpp"

// This class stores and handles the game logic for a chess game instance constructed from a FEN string
class ChessGame {
  public:
    ChessGame(std::string_view fenStr);
    ChessGame();

    // Return the bitboard of given piece type and color
    Bitboard getPieces(Piece::Type type, bool isWhite);

    /* Makes a chess move (i.e. all the relevant updates to bitboards) 
    according to the given move string, if it's valid move.
    Returned boolean tells whether the move was successful. */
    bool move(std::string_view moveStr, bool isWhite);

    // Returns all squares where the given piece can move
    Bitboard getMoveMap(Piece::Type type, bool isWhite, BBindex sq);

    // Returns all squares where pieces of given color can attack
    Bitboard getAttackMap(bool isWhite);

    /* Set piece to the given board position.
    Is called when setting the board from FEN string. */
    void setPiece(Piece::Type type, bool isWhite, int col, int row);
  private: 
    /* The first array element is for black pieces and the second for white pieces */
    // Bitboard for all pieces
    std::array<Bitboard, 2> allPieces_ {};
    // Bitboard for each peace type
    std::array<std::array<Bitboard, Piece::pieceMax>, 2> pieces_ {};

    // Returns piece type that is in given square
    std::optional<Piece::Type> getPieceInSq(bool isWhite, BBindex sq);

    // Returns true if given move is allowed 
    bool isValidMove(BBindex from, BBindex to, Piece::Type type, bool isWhite);

    // Toggle a bits representing given piece in the board
    void togglePiece(Piece::Type type, bool isWhite, BBindex sq);
};

#endif