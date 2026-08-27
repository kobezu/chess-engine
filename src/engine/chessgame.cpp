#include <iostream>
#include <optional>
#include <bit>

#include "chessgame.hpp"
#include "uci.hpp"
#include "types.hpp"
#include "bitboard.hpp"

namespace {
  // Mask for pawn start positions
  constexpr Bitboard pawnStartMasks[2] { 
    0x00FF000000000000, 
    0x000000000000FF00 
  
  };
  // Mask for each rank (a to h)
  constexpr Bitboard rankMasks[8] { 
    0x0101010101010101,
    0x0202020202020202,
    0x0404040404040404,
    0x0808080808080808,
    0x1010101010101010,
    0x2020202020202020,
    0x4040404040404040,
    0x8080808080808080
  };
  // Mask for each file (1 to 8)
  constexpr Bitboard fileMasks[8] {
    0x00000000000000FF,
    0x000000000000FF00,
    0x0000000000FF0000,
    0x00000000FF000000,
    0x000000FF00000000,
    0x0000FF0000000000,
    0x00FF000000000000,
    0xFF00000000000000,
  };
  // Mask for each diagonal
  constexpr Bitboard diagMasks[15] {
    0x0000000000000080,
    0x0000000000008040,
    0x0000000000804020,
    0x0000000080402010,
    0x0000008040201008,
    0x0000804020100804,
    0x0080402010080402,
    0x8040201008040201,
    0x4020100804020100,
    0x2010080402010000,
    0x1008040201000000,
    0x0804020100000000,
    0x0402010000000000,
    0x0201000000000000,
    0x0100000000000000
  };
  constexpr Bitboard antiDiagMasks[15] {
    0x0000000000000001,
    0x0000000000000102,
    0x0000000000010204,
    0x0000000001020408,
    0x0000000102040810,
    0x0000010204081020,
    0x0001020408102040,
    0x0102040810204080,
    0x0204081020408000,
    0x0408102040800000,
    0x0810204080000000,
    0x1020408000000000,
    0x2040800000000000,
    0x4080000000000000,
    0x8000000000000000
  };

  Bitboard getDiagMask(BBindex sq) { return diagMasks[7 - (sq % 8) + (sq / 8)]; }
  Bitboard getAntiDiagMask(BBindex sq) { return antiDiagMasks[(sq % 8) + (sq / 8)]; }
  Bitboard getRankMask(BBindex sq) { return rankMasks[sq % 8]; }
  Bitboard getFileMask(BBindex sq) { return fileMasks[sq / 8]; }

  Bitboard right(Bitboard pos) { return ~rankMasks[0] & (pos << 1); };
  Bitboard left(Bitboard pos) { return ~rankMasks[7] & (pos >> 1); };
  Bitboard up(Bitboard pos) { return pos << boardDim; }
  Bitboard down(Bitboard pos) { return pos >> boardDim; }
  Bitboard upLeft(Bitboard pos) { return ~rankMasks[7] & (pos << (boardDim - 1)); };
  Bitboard upRight(Bitboard pos) { return ~rankMasks[0] & (pos << (boardDim + 1)); };
  Bitboard downLeft(Bitboard pos) { return ~rankMasks[0] & (pos >> (boardDim - 1)); };
  Bitboard downRight(Bitboard pos) { return ~rankMasks[7] & (pos >> (boardDim + 1)); };


  Bitboard posRay(BBindex sq, Bitboard pieces, Bitboard slidingMask) {
    Bitboard posMask { ~((1ULL << sq) - 1ULL) << 1 }; // Bits set down until sq
    Bitboard targetPieces { pieces & slidingMask };
    Bitboard piecesOnRay { (targetPieces << 1) & (posMask << 1)};
    piecesOnRay &= ~piecesOnRay + 1ULL;  // Extract lowest bit
    return posMask & slidingMask & (piecesOnRay - 1ULL);  // Set bits up to the first piece on the ray direction
  }

  Bitboard negRay(BBindex sq, Bitboard pieces, Bitboard slidingMask) {
    Bitboard negMask { (1ULL << sq) - 1ULL }; // Bits set up until sq
    Bitboard targetPieces { pieces & slidingMask };
    Bitboard piecesOnRay { targetPieces & negMask };
    // Clear bits after the piece blocking the ray
    int clear { boardSize - std::__countl_zero(piecesOnRay >> 1) };
    return slidingMask & (negMask >> clear << clear);
  }

  Bitboard cycleRays(BBindex sq, Bitboard targets, Bitboard pieces, std::array<Bitboard, 2> masks) {
    for (auto mask : masks) { // Cycle all four ray directions
      Bitboard rays[2] { 
        posRay(sq, pieces, mask),
        negRay(sq, pieces, mask)
      };
      for (auto ray : rays) {
        if (ray & targets) return ray;
      }
    }
    return Bitboard {};
  }

  // This could be implemented with __builtin_clz and _builtin_ctz also
  Bitboard sliding(BBindex sq, Bitboard pieces, Bitboard slidingMask) { 
    auto pos { posRay(sq, pieces, slidingMask) };
    auto neg { negRay(sq, pieces, slidingMask) };
    return pos | neg;
  }

  Bitboard whitePawnAttack(Bitboard position) {
    return upLeft(position) | upRight(position);
  }

  Bitboard blackPawnAttack(Bitboard position) {
    return downLeft(position) | downRight(position);
  }

  Bitboard rookAttack(BBindex sq, Bitboard pieces) {
    Bitboard moves = 
      sliding(sq, pieces, getRankMask(sq)) |
      sliding(sq, pieces, getFileMask(sq));
    return moves;
  }

  Bitboard bishopAttack(BBindex sq, Bitboard pieces) {
    Bitboard moves = 
      sliding(sq, pieces, getDiagMask(sq)) |
      sliding(sq, pieces, getAntiDiagMask(sq));
    return moves;
  }

  Bitboard queenAttack(BBindex sq, Bitboard pieces) {
    Bitboard moves = 
      bishopAttack(sq, pieces) |
      rookAttack(sq, pieces);
    return moves;
  }

  Bitboard knightAttack(Bitboard position) {
    int shifts[4] { boardDim + 2, 2 * boardDim + 1, 2 * boardDim - 1, boardDim - 2 };
    Bitboard moves = 
      (~rankMasks[0] & ~rankMasks[1] & (position << shifts[0])) |   // Right up moves
      (~rankMasks[0] & (position << shifts[1])) | 
      (~rankMasks[7] & (position << shifts[2])) |                // Left up moves
      (~rankMasks[7] & ~rankMasks[6] & (position << shifts[3])) |
      (~rankMasks[7] & ~rankMasks[6] & (position >> shifts[0])) |   // Left down moves
      (~rankMasks[7] & (position >> shifts[1])) | 
      (~rankMasks[0] & (position >> shifts[2])) |                // Right down moves
      (~rankMasks[0] & ~rankMasks[1] & (position >> shifts[3]));
    return moves;
  }

  Bitboard kingAttack(Bitboard position) {
    Bitboard moves = 
      up(position) |
      down(position) |
      right(position) |
      left(position) |
      upLeft(position) |
      upRight(position) |
      downLeft(position) |
      downRight(position);
    return moves;
  }

  // TODO: is this inlined?
  // Helper for getting attack maps for sliding pieces
  template<typename F>
  Bitboard getSlidingAttacks(Bitboard positions, Bitboard bothPieces, F getAttack) {
    // Get attacks for each position individually
    Bitboard attacks {};
    while (positions) {
      BBindex sq = BB::firstSq(positions);
      attacks |= getAttack(sq, bothPieces);
      positions &= positions - 1; // Clear this position
    }
    return attacks;
  }


  // Convert chess file rank notation to bitboard index
  BBindex chessToBB(char col, char row) {
    return (col - 'a') + (row - '1') * boardDim;
  };
}

ChessGame::ChessGame(std::string_view fenStr) {
  Uci::setPieces(this, fenStr);
};

ChessGame::ChessGame() {
  Uci::setPieces(this);
};

Bitboard ChessGame::getPieces(Piece::Type type, bool isWhite) {
  return pieces_[isWhite][type];
};

bool ChessGame::move(std::string_view moveStr, bool isWhite) {
  if (!Uci::isValidMoveStr(moveStr)) return false;
  BBindex from = chessToBB(moveStr[0], moveStr[1]);
  BBindex to = chessToBB(moveStr[2], moveStr[3]);

  auto pieceType { getPieceInSq(isWhite, from) };
  // Check move validity before moving
  if(pieceType && isValidMove(from, to, pieceType.value(), isWhite)) {
    // Move the piece
    togglePiece(pieceType.value(), isWhite, from);
    togglePiece(pieceType.value(), isWhite, to);
    // Remove potential enemy piece
    auto enemyPiece = getPieceInSq(!isWhite, to);
    if (enemyPiece) {
      togglePiece(enemyPiece.value(), !isWhite, to);
    }
    // TODO: doesn't work if two distinct checks (could also matter for valid move checking) (note only king can move)
    // TODO: also getAttackMap doesn't check for checks
    if (!getAttackMap(!isWhite)) { std::cout << "CHECKMATE!\n"; }
    return true;
  }
  return false;
}

std::optional<Piece::Type> ChessGame::getPieceInSq(bool isWhite, BBindex sq) {
  Piece::Type pieceInSq { Piece::pieceMax };
  for (int type = 0; type < Piece::pieceMax; ++type) {
    if (BB::test(pieces_[isWhite][type], sq)) {
      pieceInSq = static_cast<Piece::Type>(type);
      break;
    }
  }
  if (pieceInSq == Piece::pieceMax) return {}; // Piece not found
  return pieceInSq; // Piece found
}

bool ChessGame::isValidMove(BBindex from, BBindex to, Piece::Type type, bool isWhite) {
  return BB::test(getMoveMap(type, isWhite, from), to);
}

Bitboard ChessGame::getMoveMap(Piece::Type type, bool isWhite, BBindex sq) {
  Bitboard enemyPieces { allPieces_[!isWhite] };
  Bitboard ownPieces { allPieces_[isWhite] };
  Bitboard bothPieces { ownPieces | enemyPieces };
  Bitboard position { 1ULL << sq };

  Bitboard moveMap {};
  switch (type) 
  {
    case Piece::pawn: 
      if (isWhite) {
        // Forward movement (allowed if free space)
        moveMap = ~bothPieces & up(position); 
        // Double movement (allowed if free space in between and still in starting position)
        moveMap |= ~bothPieces & (moveMap << boardDim) & ((position & pawnStartMasks[isWhite]) << 2 * boardDim);
        // Pawn attack (allow movement only if there is enemy piece)
        moveMap |= enemyPieces & whitePawnAttack(position);
        // TODO: En passant

      } else { // Move down with black pieces
        moveMap = ~bothPieces & down(position); 
        moveMap |= ~bothPieces & (moveMap >> boardDim) & ((position & pawnStartMasks[isWhite]) >> 2 * boardDim);
        moveMap |= enemyPieces & blackPawnAttack(position);
      }
      break;
    case Piece::rook:
      moveMap = ~ownPieces & rookAttack(sq, bothPieces);
      break;
    case Piece::bishop: 
      moveMap = ~ownPieces & bishopAttack(sq, bothPieces);
      break;
    case Piece::queen: 
      moveMap = ~ownPieces & queenAttack(sq, bothPieces);
      break;
    case Piece::knight: 
      moveMap = ~ownPieces & knightAttack(position);
      break;
    case Piece::king: 
      // TODO: castling
      moveMap = ~ownPieces & kingAttack(position);
      moveMap &= ~getAttackMap(!isWhite); // cant't move to enemy attacked square
      break;
    default: 
      break;
  }

  // TODO: Check whether non sliding pieces are threatening king
  // TODO: Bug: pieces in absolute pin can move to block another sliding king attack
  // Allow only moves that don't result king in check ()
  Bitboard negatePos { bothPieces - position };
  Bitboard kingSq = BB::firstSq(pieces_[isWhite][Piece::king]);

  std::array<Bitboard, 2> diagRays {getDiagMask(kingSq), getAntiDiagMask(kingSq)};
  std::array<Bitboard, 2> lineRays {getFileMask(kingSq), getRankMask(kingSq)};

  Bitboard revealedAttack =
    cycleRays(kingSq, getPieces(Piece::bishop, !isWhite), negatePos, diagRays) |
    cycleRays(kingSq, getPieces(Piece::rook, !isWhite), negatePos, lineRays) |
    cycleRays(kingSq, getPieces(Piece::queen, !isWhite), negatePos, diagRays) |
    cycleRays(kingSq, getPieces(Piece::queen, !isWhite), negatePos, lineRays); // TODO: check queen with rooks and bishops

  if (revealedAttack) {
    moveMap &= revealedAttack;
  }

  return moveMap;
}

Bitboard ChessGame::getAttackMap(bool isWhite) {
  auto pieces {pieces_[isWhite]};
  auto bothPieces {allPieces_[0] | allPieces_[1]};
  Bitboard attackMap {};

  using namespace Piece;
  // TODO: doesn't account king in check 
  attackMap = isWhite ? whitePawnAttack(pieces[pawn]) : blackPawnAttack(pieces[pawn]);
  attackMap |= knightAttack(pieces[knight]);
  attackMap |= kingAttack(pieces[king]);
  attackMap |= getSlidingAttacks(pieces[rook], bothPieces, rookAttack);
  attackMap |= getSlidingAttacks(pieces[bishop], bothPieces, bishopAttack);
  attackMap |= getSlidingAttacks(pieces[queen], bothPieces, queenAttack);
  return attackMap;
}

void ChessGame::togglePiece(Piece::Type type, bool isWhite, BBindex sq) {
  for (auto bb : { &pieces_[isWhite][type], &allPieces_[isWhite] } ) { 
    BB::flip(*bb, sq); 
  }
}

void ChessGame::setPiece(Piece::Type type, bool isWhite, int col, int row) {
  togglePiece(type, isWhite, row * boardDim + col);
}