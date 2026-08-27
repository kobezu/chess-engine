// chessboard.cpp
#include <optional>
#include <bit>

#include "raylib-cpp.hpp"

#include "chessboard.hpp"
#include "boardtile.hpp"
#include "chesspiece.hpp"
#include "types.hpp"
#include "chessgame.hpp"

ChessBoard::ChessBoard(ChessGame* game, bool whitePlayer, RVector2 pos, float tileSize)
  : game_ { game }
  , whitePlayer_ { whitePlayer }
  , tileSize_ { tileSize }
  , boardSize_ { boardDim * tileSize_ }
  , boardTexture_ { boardSize_, boardSize_ }
{
  // Load the chess board texture
  BeginTextureMode(boardTexture_);
    for (int col = 0; col < boardDim; ++col) 
    {
      for (int row = 0; row < boardDim; ++row)
      {   
        // Make chess color pattern 
        RColor tileColor = ((col + row) % 2) ? LIGHTGRAY : DARKGRAY;

        RRectangle tile{ col * tileSize, row * tileSize, tileSize, tileSize };
        tile.Draw(tileColor);
      }
    }

    // Add chess coordinates to the board texture
    for (int i = 0; i < boardDim; ++i) {
      auto rankText { RText(std::string{ colToRank(i) }) };
      auto fileText { RText(std::string{ rowToFile(i) }) };
      rankText.Draw( i * tileSize + tileSize / 2, 0 );
      fileText.Draw( 0 , i * tileSize + tileSize / 2 );
    }
  EndTextureMode();

  setBoardTiles(pos);


  // Sets the board up with default piece setup
  bool boardInit = true;

  updateBoard();

  if (boardInit) {
    TraceLog(LOG_INFO, "CHESSBOARD: Board state initialized successfully");
  } else {
    TraceLog(LOG_ERROR, "CHESSBOARD: Failed to initialize board state");
  };
}

// TODO: separate setScenePos and setBoardTiles
void ChessBoard::setBoardTiles(RVector2 pos) {
  scenePos_ = pos;
  // Update Rectangle positions for tiles
  for (int col = 0; col < boardDim; ++col) 
  {
    for (int row = 0; row < boardDim; ++row)
    {
      RVector2 tilePos{ scenePos_.Add({ col * tileSize_, row * tileSize_ }) };

      tiles_[col + row * boardDim].coords = getChessCoords(row, col);
      tiles_[col + row * boardDim].rectangle = RRectangle{tilePos, RVector2{ tileSize_, tileSize_ }};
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

  selectTile(row, col);
}

void ChessBoard::selectTile(int row, int col) {
  // If old selection had a piece, move it to the newly selected tile
  int index = row * boardDim + col;
  auto oldTile { selectedTile_ };
  auto newTile { &tiles_[index] };

  // TODO: allow only movement on own turn
  bool isSelectedPiece = oldTile && oldTile->piece;
  if (!isSelectedPiece) {
    if (newTile->piece) {
      targetPiece(newTile->piece.value(), index);
    }
  }
  else {
    std::string moveStr { oldTile->coords + newTile->coords }; 
    
    if (game_->move(moveStr, oldTile->piece.value().isWhite)) {
      TraceLog(LOG_INFO, moveStr.c_str());
      oldTile->piece.reset();
      updateBoard();

      for (bool isWhite : {0, 1}) { attackMaps_[isWhite] = game_->getAttackMap(isWhite); }
      moveMap_ = {};
      selectedTile_ = {};
      return;
    } else if (newTile->piece) {
      targetPiece(newTile->piece.value(), index);
    } else {
      moveMap_ = {};
    }
  }
  
  selectedTile_ = newTile;
}

void ChessBoard::updateBoard() {
  for (int piece = 0; piece < Piece::pieceMax; ++piece) {
    for (bool isWhite : {0, 1}) {
      auto pieceType = static_cast<Piece::Type>(piece);
      // Bitboard for the piece type
      auto bb = game_->getPieces(pieceType, isWhite);

      // Extract piece coordinates from the bitboard 
      while (bb) {
        BBindex i = std::__countr_zero(bb); // Index of the least significant (active) bit
        setPiece(pieceType, isWhite, bbToTileIndex(i));

        bb &= bb - 1; // Erase the least significant (active) bit
      }
    }
  }
}

// Place piece with given type and position to the board
void ChessBoard::setPiece(Piece::Type type, bool isWhite, int index) {
  BoardTile* tile = &tiles_[index];
  auto rectangle = tile->rectangle;
  tile->piece.emplace(ChessPiece{ type, isWhite });
}

void ChessBoard::targetPiece(ChessPiece piece, int tileIndex) {
  moveMap_ = game_->getMoveMap(piece.type, piece.isWhite, bbToTileIndex(tileIndex));
}

void ChessBoard::Draw() {
  boardTexture_.GetTexture().Draw(scenePos_);

  if (selectedTile_) {
    selectedTile_->rectangle.Draw(YELLOW);
  }

  if (moveMap_) {
    for (auto& tile : tilesFromBb(moveMap_.value())) {
      tile->rectangle.Draw(BLUE);
    }
  }
  
  for (auto& tile : tiles_) 
  {
    tile.Draw();
  }
}

void ChessBoard::DrawAttackMap(bool isWhite) {
  for (auto& tile : tilesFromBb(attackMaps_[isWhite])) {
    tile->rectangle.Draw(RED);
  }
}

std::vector<BoardTile*> ChessBoard::tilesFromBb(Bitboard bb) {
  std::vector<BoardTile*> tiles {};

  while (bb) {
    int i = std::__countr_zero(bb); // Index of the least significant (active) bit
    tiles.push_back( &tiles_[bbToTileIndex(i)] );
    bb &= bb - 1; // Erase the least significant (active) bit
  }
  return tiles;
}

int ChessBoard::bbToTileIndex(int index) {
  int row { (boardDim - 1) - index / boardDim };
  int col { index % boardDim };
  
  if (!whitePlayer_) {   // Invert rows and columns if player controls black
    row = (boardDim - 1) - row;
    col = (boardDim - 1) - col; 
  }
  
  return row * boardDim + col;  
}

char ChessBoard::rowToFile(int row) {
  row = whitePlayer_ ? (boardDim - 1) - row : row;
  return '1' + row;
};

char ChessBoard::colToRank(int col) {
  col = whitePlayer_ ? col : (boardDim - 1) - col;
  return 'a' + col;
};

std::string ChessBoard::getChessCoords(int row, int col) {
  return std::string({ colToRank(col), rowToFile(row) });
}
