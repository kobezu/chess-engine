// chessboard.hpp
#ifndef CHESS_ENGINE_SRC_GUI_CHESSBOARD_HPP
#define CHESS_ENGINE_SRC_GUI_CHESSBOARD_HPP

#include <array>
#include <string>

#include "raylib-cpp.hpp"

#include "boardtile.hpp"
#include "chesspiece.hpp"
#include "chessgame.hpp"
#include "types.hpp"
#include "bitboard.hpp"

class ChessBoard {
  public:
    ChessBoard(ChessGame* game, bool whitePlayer, RVector2 pos, float tileSize);

    // Sets the board position in the scene
    void setBoardTiles(RVector2 pos);

    // Selects the tile in the clicked scene position
    void click(RVector2 scenePos);

    void selectTile(int row, int col);

    // Draws the chessboard; is called after all updates are done in the board
    void Draw();
    void DrawAttackMap(bool isWhite);

  private:
    ChessGame* game_ {};  // The chess game instance
    bool whitePlayer_;

    int tileSize_;
    int boardSize_;
    RVector2 scenePos_ {};    // Board position in the scene

    RRenderTexture2D boardTexture_ {};     // Chessboard background texture

    std::array<BoardTile, boardSize> tiles_ {}; // Chessboard tiles
    
    BoardTile* selectedTile_ {};
    std::optional<Bitboard> moveMap_ {};
    Bitboard attackMaps_[2] {};

    void updateBoard();
    void setPiece(Piece::Type type, bool isWhite, int index);
    // Visualize movement map of the piece in the given tileIndex
    void targetPiece(ChessPiece piece, int tileIndex);

    // Board tiles from bitboard
    std::vector<BoardTile*> tilesFromBb(Bitboard bb);
    
    // Translate bitboard index to tile index and vice versa
    int bbToTileIndex(int index); 

    // Translate tile coords to chessboard coords
    char rowToFile(int row);
    char colToRank(int col);
    std::string getChessCoords(int row, int col);
};

#endif