Chess Game instance has:
  [ x ] bitboard for all the piece types
    - made with std::map<Piece, Bitboard>
  [ x ] function to move a piece
  [ x ] function to return all valid moves for a piece
  [  ] check for checkmate or draw
    - identical position three times results draw
  [ ] support pawn promotion


Moves that result king in check:
  1. king was already in check and the move doesn't prevent it
    - check this before the move or keep a boolean value
  2. the move reveals opponents sliding piece
    - check this always
  3. the king moves to attacked square
    - check only when king moves 