#pragma once

#include "XO_Game.h"   // We build on top of the XO example (XOBoard)
#include <memory>
#include <vector>

/**
 * Memory Tic-Tac-Toe (Group game #13)
 *
 * Rules are exactly the same as normal X-O (3x3, three in a row wins),
 * but every mark is hidden on the screen right after it is placed.
 * Players must remember where X and O are.
 *
 * Design: MemoryBoard inherits from XOBoard, so it reuses all the X-O rules
 * (update_board, is_win, is_draw, undo_move, get_valid_moves).
 * It only changes WHAT IS SHOWN on the screen by overriding get_display_matrix().
 * The real symbols stay stored in the board, so win checking still works.
 */
class MemoryBoard : public XOBoard {
private:
    static constexpr char EMPTY = ' ';   // An empty cell (same blank used by XOBoard)
    static constexpr char HIDDEN = '#';  // What a used cell looks like on screen

    // True when the game has ended (someone won or the board is full)
    bool game_finished() const;

public:
    MemoryBoard();

    // Shows '#' instead of X/O while the game is running, and reveals everything at the end
    std::vector<std::vector<char>> get_display_matrix() const override;

    // Makes a copy of this board (used by the Smart AI to try moves)
    std::unique_ptr<bgf::Board<char>> clone() const override;
};
