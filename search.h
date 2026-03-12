#pragma once
#include "core.h"
#include <vector>

int move_order_score(const Move& move);
std::vector<Move> ordered_moves(const Position& pos);
int quiescence(Position& pos, int alpha, int beta);
int negamax(Position& pos, int depth, int alpha, int beta, int ply = 0);
std::pair<std::optional<Move>, int> find_best_move(Position& pos, int depth);