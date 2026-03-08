// chessboard.cpp
#include <optional>

#include "raylib-cpp.hpp"

#include "chessboard.hpp"
#include "boardtile.hpp"
#include "chesspiece.hpp"
#include "piece.hpp"


namespace 
{
  // Returns true if given FEN string is valid
  bool isValidFEN(std::string_view fenString) {
    int row = 0;
    int col = 0;
    for (char c : fenString) {
      if (c == ' ') break; // Space marks the end of piece placements
      if (c == '/') { // Next row
        row++;
        col = 0;
        if (row >= 8) return false;
      } else if (std::isdigit(c)) {
        col += c - '0'; // Skip empty squares
        if (col > 8) return false;
      } else {
        col++;
        if (col > 8) return false;
      }
    }
    // Should be at the last row and col at this point
    if (row != 7 || col != 8) return false; 
    return true;
  }

  // Creates ChessPiece from UCI symbol and places it to the provided board tile
  void createPieceFromUCI(char symbol, BoardTile* tile) {
    bool isWhite = std::isupper(symbol);
    auto rectangle = tile->rectangle;
    switch (std::toupper(symbol)) {
      case 'K':
        tile->piece = std::make_unique<ChessPiece>(Piece::king, isWhite, rectangle);
        break;
      case 'Q':
        tile->piece = std::make_unique<ChessPiece>(Piece::queen, isWhite, rectangle);
        break;
      case 'R':
        tile->piece = std::make_unique<ChessPiece>(Piece::rook, isWhite, rectangle);
        break;
      case 'B':
        tile->piece = std::make_unique<ChessPiece>(Piece::bishop, isWhite, rectangle);
        break;
      case 'N':
        tile->piece = std::make_unique<ChessPiece>(Piece::knight, isWhite, rectangle);
        break;
      case 'P':
        tile->piece = std::make_unique<ChessPiece>(Piece::pawn, isWhite, rectangle);
        break;
      default: return;
    }
  }
}

ChessBoard::ChessBoard(RVector2 pos, float tileSize)
  : tileSize_ { tileSize }
  , boardSize_ { boardDim_ * static_cast<int>(tileSize_) }
  , boardTexture_ { boardSize_, boardSize_ }
{
  // Load the chess board texture
  BeginTextureMode(boardTexture_);
    for (int col = 0; col < boardDim_; ++col) 
    {
      for (int row = 0; row < boardDim_; ++row)
      {   
        // Make chess color pattern 
        RColor tileColor = ((col + row) % 2)  
          ? LIGHTGRAY 
          : DARKGRAY;

        RRectangle tile{ col * tileSize, row * tileSize, tileSize, tileSize };
        tile.Draw(tileColor);
      }
    }
  EndTextureMode();

  setScenePos(pos);

  if (setBoardState("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")) {
    TraceLog(LOG_INFO, "CHESSBOARD: Board state initialized successfully");
  } else {
    TraceLog(LOG_ERROR, "CHESSBOARD: Failed to initialize board state, make sure the provided FEN string is valid");
  };
}

void ChessBoard::setScenePos(RVector2 pos) {
  scenePos_ = pos;
  // Update Rectangle positions for tiles
  for (int col = 0; col < boardDim_; ++col) 
  {
    for (int row = 0; row < boardDim_; ++row)
    {
      RVector2 tilePos{ scenePos_.Add({ col * tileSize_, row * tileSize_ }) };

      tiles_[col][row].rectangle = RRectangle{tilePos, RVector2{ tileSize_, tileSize_ }};
    }
  }
}

void ChessBoard::click(RVector2 sceneCoords) {
  RVector2 boardCoords { sceneCoords - scenePos_ };

  // Check out of bounds
  if (boardCoords.x < 0 || boardCoords.y < 0 || boardCoords.x >= boardSize_ || boardCoords.y >= boardSize_) {
    return;
  }

  int col = static_cast<int>(boardCoords.x / tileSize_);
  int row = static_cast<int>(boardCoords.y / tileSize_);

  setSelectedTile(&tiles_[col][row]);
}

void ChessBoard::setSelectedTile(BoardTile* tile) {
  // If old selection had a piece, move it to the newly selected tile
  if (selectedTile_ && selectedTile_->piece && !tile->piece) {
    tile->piece = std::move(selectedTile_->piece);
  }

  selectedTile_ = tile;
}

bool ChessBoard::setBoardState(std::string_view fenString) {
  if (!isValidFEN(fenString)) return false;
  int row = 0;
  int col = 0;
  for (char c : fenString) {
    if (c == ' ') break; // Space marks the end of piece placements
    if (c == '/') { // Next row
      row++;
      col = 0;
    } else if (std::isdigit(c)) {
      col += c - '0'; // Skip empty squares
    } else {
      BoardTile* tile = &tiles_[col][row];
      createPieceFromUCI(c, tile);
      col++;
    }
  }
  return true;
}

void ChessBoard::Draw() {
  boardTexture_.GetTexture().Draw(scenePos_);

  if (selectedTile_) {
    selectedTile_->rectangle.Draw(YELLOW);
  }
  
  for (int col = 0; col < boardDim_; ++col) 
  {
    for (int row = 0; row < boardDim_; ++row)
    {
      tiles_[row][col].Draw();
    }
  }
  
}