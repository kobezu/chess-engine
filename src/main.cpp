#include <optional>
#include <iostream>
#include <filesystem>

#include "raylib-cpp.hpp"

#include "chessboard.hpp"
#include "textures.hpp"

constexpr int screenWidth = 600;
constexpr int screenHeight = 600;

int main()
{
    RWindow window { screenWidth, screenHeight, "Chess GUI" };
    SetTargetFPS(60);   // Set the game to run at 60 frames-per-second

    loadPieceTextures();
    
    ChessBoard chessBoard { { 0.0f, 0.0f }, screenWidth / 8 };
    RVector2 mousePoint { 0.0f, 0.0f };

    // Main game loop
    while (!window.ShouldClose())    // Detect window close button or ESC key
    {   
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            mousePoint = GetMousePosition();
            chessBoard.click(mousePoint);   // Highlight clicked tile
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            chessBoard.Draw();
        EndDrawing();
    }

    return 0;
}
