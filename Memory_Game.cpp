#include "Memory_Game.h"

// ==================== MemoryBoard ====================

// Same 3x3 board as X-O: we just call the XOBoard constructor
MemoryBoard::MemoryBoard()
    : XOBoard() {
}

bool MemoryBoard::game_finished() const {
    // is_win() needs a Player, so we make two temporary "probe" players
    // only to ask: did X win? did O win?
    bgf::Player<char> x_probe("X", 'X', bgf::PlayerType::HUMAN);
    bgf::Player<char> o_probe("O", 'O', bgf::PlayerType::HUMAN);

    return n_moves == 9 || is_win(x_probe) || is_win(o_probe);
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    // When the game is over, show the real board so players can see what happened
    if (game_finished()) {
        return board;
    }

    // Otherwise make a COPY of the board and hide every used cell.
    // The real board is not changed, only the copy that goes to the screen.
    std::vector<std::vector<char>> hidden = board;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (hidden[i][j] != EMPTY) {
                hidden[i][j] = HIDDEN;
            }
        }
    }
    return hidden;
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    // Must return a MemoryBoard (not an XOBoard), so the copy keeps the same type
    return std::make_unique<MemoryBoard>(*this);
}
