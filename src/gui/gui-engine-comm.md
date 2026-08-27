### GUI - engine communication 

1. When the board updates
  -> set pieces according piece-wise bitboards

2. When clicking a piece (your own piece on your turn)
  -> return valid move options according the move generation

3. When making a move allow it only if it's one of the move options
  -> call the move from the engine side and update board