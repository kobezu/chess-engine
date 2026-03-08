// chessboard.hpp
#ifndef CHESS_ENGINE_SRC_CHESSBOARD_HPP
#define CHESS_ENGINE_SRC_CHESSBOARD_HPP

#include <optional>
#include <vector>
#include <memory>

#include "raylib-cpp.hpp"

#include "boardtile.hpp"
#include "chesspiece.hpp"

constexpr std::string_view pathToPieces =  "../resources/pieces/";

class ChessBoard {
  public:
    ChessBoard(RVector2 pos, float tileSize);

    // Sets the board position in the scene
    void setScenePos(RVector2 pos);

    // Selects the tile in the clicked scene position
    void click(RVector2 scenePos);

    void setSelectedTile(BoardTile* tile);

    // Sets the board state from FEN string
    bool setBoardState(std::string_view fenString);

    // Draws the chessboard; is called when all updates are done in the board
    void Draw();

  private:
    static constexpr int boardDim_ { 8 };
    float tileSize_;
    int boardSize_;

    RVector2 scenePos_ {};    // Board position in the scene
    BoardTile tiles_[boardDim_][boardDim_] {};     // Chessboard tiles
    RRenderTexture2D boardTexture_ {};     // Chessboard background texture
    BoardTile* selectedTile_ {};

    std::vector<std::unique_ptr<ChessPiece>> pieces_{ boardDim_ * 4 };
};

#endif