#include "search.h"
#include "constants.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>
#include <functional>

extern std::string to_fen(const Position& pos);

std::string get_base_fen(const std::string& full_fen) {
    int spaces = 0;
    std::string base = "";
    base.reserve(64);

    for (char c : full_fen) {
        if (c == ' ') spaces++;
        if (spaces == 2) break;
        base += c;
    }

    return base;
}

static const std::unordered_map<std::string, std::string> OPENING_BOOK = {

    // --- WHITE REPERTOIRE ---

    // 1. e4
    {"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w", "e2e4"},


    // ---------------------------
    // Ruy Lopez (Morphy Defense)
    // ---------------------------
    {"rnbqkbnr/pppp1ppp/8/4p3/4P3/8/PPPP1PPP/RNBQKBNR w", "g1f3"},
    {"r1bqkbnr/pppp1ppp/2n5/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R w", "f1b5"},
    {"r1bqkbnr/1ppp1ppp/p1n5/1B2p3/4P3/5N2/PPPP1PPP/RNBQK2R w", "b5a4"},
    {"r1bqkb1r/1ppp1ppp/p1n2n2/4p3/B3P3/5N2/PPPP1PPP/RNBQK2R w", "e1g1"},

    // Closed Ruy Lopez
    {"r1bqk2r/1ppp1ppp/p1n2n2/4p3/B3P3/5N2/PPPP1PPP/RNBQ1RK1 w", "f1e1"},

    // Open Ruy Lopez
    {"r1bqkb1r/1ppp1ppp/p1n5/4p3/B3n3/5N2/PPPP1PPP/RNBQ1RK1 w", "d2d4"},


    // ---------------------------
    // Sicilian Defense
    // ---------------------------

    // 1.e4 c5 2.d4 (enter Morra)
    {"rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w", "d2d4"},

    // 2...cxd4 3.c3 (Smith-Morra Gambit)
    {"rnbqkbnr/pp1ppppp/8/2p5/3pP3/8/PPP2PPP/RNBQKBNR w", "c2c3"},

    // Accepted Morra: 3...dxc3 4.Nxc3
    {"rnbqkbnr/pp1ppppp/8/2p5/8/2p5/PP3PPP/RNBQKBNR w", "b1c3"},

    // Development
    {"rnbqkbnr/pp1ppppp/8/2p5/8/2N5/PP3PPP/RNBQKBNR w", "g1f3"},
    {"rnbqkb1r/pp1ppppp/5n2/2p5/8/2N5/PP3PPP/RNBQKB1R w", "f1c4"},
    {"rnbqkb1r/pp1ppppp/5n2/2p5/2B5/2N5/PP3PPP/RNBQK2R w", "e1g1"},


    // ---------------------------
    // French Defense (Advance)
    // ---------------------------
    {"rnbqkbnr/pppp1ppp/4p3/8/4P3/8/PPPP1PPP/RNBQKBNR w", "d2d4"},
    {"rnbqkbnr/ppp2ppp/4p3/3p4/3PP3/8/PPP2PPP/RNBQKBNR w", "e4e5"},
    {"rnbqkbnr/pp3ppp/4p3/2ppP3/3P4/8/PPP2PPP/RNBQKBNR w", "c2c3"},
    {"r1bqkbnr/pp3ppp/2n1p3/2ppP3/3P4/2P5/PP3PPP/RNBQKBNR w", "g1f3"},
    {"r1b1kbnr/pp3ppp/1qn1p3/2ppP3/3P4/2P2N2/PP3PPP/RNBQKB1R w", "a2a3"},


    // ---------------------------
    // Caro-Kann (Advance)
    // ---------------------------
    {"rnbqkbnr/pp1ppppp/2p5/8/4P3/8/PPPP1PPP/RNBQKBNR w", "d2d4"},
    {"rnbqkbnr/pp2pppp/2p5/3p4/3PP3/8/PPP2PPP/RNBQKBNR w", "e4e5"},
    {"rn1qkbnr/pp2pppp/2p5/3pPb2/3P4/8/PPP2PPP/RNBQKBNR w", "h2h4"},
    {"rn1qkbnr/pp2ppp1/2p5/3pPb1p/3P3P/8/PPP2PP1/RNBQKBNR w", "c2c4"},



    // ===========================
    // --- BLACK REPERTOIRE ---
    // ===========================

    // Responding to 1.e4
    {"rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b", "c7c5"},


    // ---------------------------
    // Sicilian Najdorf
    // ---------------------------
    {"rnbqkbnr/pp1ppppp/8/2p5/4P3/5N2/PPPP1PPP/RNBQKB1R b", "d7d6"},
    {"rnbqkbnr/pp2pppp/3p4/2p5/3PP3/5N2/PPP2PPP/RNBQKB1R b", "c5d4"},
    {"rnbqkbnr/pp2pppp/3p4/8/3NP3/8/PPP2PPP/RNBQKB1R b", "g8f6"},
    {"rnbqkb1r/pp2pppp/3p1n2/8/3NP3/2N5/PPP2PPP/R1BQKB1R b", "a7a6"},

    // English Attack
    {"rnbqkb1r/1p2pppp/p2p1n2/8/3NP3/2N1B3/PPP2PPP/R2QKB1R b", "e7e5"},

    // Bg5 line
    {"rnbqkb1r/1p2pppp/p2p1n2/6B1/3NP3/2N5/PPP2PPP/R2QKB1R b", "e7e6"},


    // ---------------------------
    // Smith-Morra Defense
    // ---------------------------

    // after 2. d4
    {"rnbqkbnr/pp1ppppp/8/2p5/3PP3/8/PPP2PPP/RNBQKBNR b", "c5d4"},

    // after 3.c3
    {"rnbqkbnr/pp1ppppp/8/8/3pP3/2P5/PP3PPP/RNBQKBNR b", "d4c3"},

    // after 4.Nxc3
    {"rnbqkbnr/pp1ppppp/8/8/4P3/2N5/PP3PPP/R1BQKBNR b", "b8c6"},
    {"r1bqkbnr/pp1ppppp/2n5/8/4P3/2N2N2/PP3PPP/R1BQKB1R b", "e7e6"},
    {"r1bqkbnr/pp1p1ppp/2n1p3/8/2B1P3/2N2N2/PP3PPP/R1BQK2R b", "a7a6"},


    // ---------------------------
    // Closed Sicilian
    // ---------------------------
    {"rnbqkbnr/pp1ppppp/8/2p5/4P3/2N5/PPPP1PPP/R1BQKBNR b", "b8c6"},
    {"r1bqkbnr/pp1ppppp/2n5/2p5/4P3/2N3P1/PPPP1P1P/R1BQKBNR b", "g7g6"},
    {"r1bqkbnr/pp1ppp1p/2n3p1/2p5/4P3/2N3P1/PPPP1PBP/R1BQK1NR b", "f8g7"},
    {"r1bqk1nr/pp1pppbp/2n3p1/2p5/4P3/2NP2P1/PPP2PBP/R1BQK1NR b", "d7d6"},


    // ---------------------------
    // QGD vs 1.d4
    // ---------------------------
    {"rnbqkbnr/pppppppp/8/8/3P4/8/PPP1PPPP/RNBQKBNR b", "d7d5"},
    {"rnbqkbnr/ppp1pppp/8/3p4/2PP4/8/PP2PPPP/RNBQKBNR b", "e7e6"},
    {"rnbqkbnr/ppp2ppp/4p3/3p4/2PP4/2N5/PP2PPPP/R1BQKBNR b", "g8f6"},
    {"rnbqkb1r/ppp2ppp/4pn2/3p2B1/2PP4/2N5/PP2PPPP/R2QKBNR b", "f8e7"},
    {"rnbqk2r/ppp1bppp/4pn2/3p2B1/2PP4/2N1P3/PP3PPP/R2QKBNR b", "e8g8"},
    {"rnbq1rk1/ppp1bppp/4pn2/3p2B1/2PP4/2N1PN2/PP3PPP/R2QKB1R b", "h7h6"}
};

enum class TTFlag { NONE, EXACT, LOWERBOUND, UPPERBOUND };

struct TTEntry {
    size_t hash_key;
    int score;
    int depth;
    TTFlag flag;
};

const int TT_SIZE = 1000000;

static std::vector<TTEntry> TT(TT_SIZE, {0, 0, 0, TTFlag::NONE});
static std::vector<Move> killer_moves(100, Move(0, 0));

int move_order_score(const Move& move, int ply) {
    int score = 0;

    if (move.captured != '.') {
        int victim = PIECE_VALUES.at(move.captured);
        int attacker = PIECE_VALUES.at(move.piece);
        score += 10 * victim - attacker;
    } else {
        if (killer_moves[ply].from_sq == move.from_sq &&
            killer_moves[ply].to_sq == move.to_sq) {
            score += 5000;
        }
    }

    if (move.promotion) score += PIECE_VALUES.at(move.promotion);
    if (move.is_castle) score += 30;

    return score;
}

std::vector<Move> ordered_moves(const Position& pos, int ply) {
    std::vector<Move> moves = pos.legal_moves_list();

    std::stable_sort(
        moves.begin(), moves.end(),
        [ply](const Move& a, const Move& b) {
            return move_order_score(a, ply) > move_order_score(b, ply);
        }
    );

    return moves;
}

int quiescence(Position& pos, int alpha, int beta) {
    int stand_pat = evaluate(pos);

    if (stand_pat >= beta) return beta;
    if (stand_pat > alpha) alpha = stand_pat;

    std::vector<Move> moves = pos.legal_moves_list();
    std::vector<Move> cap_moves;
    cap_moves.reserve(moves.size());

    for (const auto& m : moves) {
        if (m.captured != '.' || m.is_ep || m.promotion)
            cap_moves.push_back(m);
    }

    std::stable_sort(
        cap_moves.begin(), cap_moves.end(),
        [](const Move& a, const Move& b) {
            return move_order_score(a, 0) > move_order_score(b, 0);
        }
    );

    for (const auto& move : cap_moves) {
        Position child = pos.make_move(move);
        int score = -quiescence(child, -beta, -alpha);

        if (score >= beta) return beta;
        if (score > alpha) alpha = score;
    }

    return alpha;
}

int negamax(Position& pos, int depth, int alpha, int beta, int ply) {
    std::string state_str = pos.repetition_key();
    size_t hash = std::hash<std::string>{}(state_str);
    int index = hash % TT_SIZE;

    // Transposition table lookup
    if (TT[index].flag != TTFlag::NONE &&
        TT[index].hash_key == hash &&
        TT[index].depth >= depth) 
    {
        if (TT[index].flag == TTFlag::EXACT)
            return TT[index].score;

        if (TT[index].flag == TTFlag::LOWERBOUND &&
            TT[index].score >= beta)
            return TT[index].score;

        if (TT[index].flag == TTFlag::UPPERBOUND &&
            TT[index].score <= alpha)
            return TT[index].score;
    }

    int alpha_orig = alpha;

    auto terminal = pos.terminal_state();
    if (terminal) {
        if (terminal->type == "checkmate")
            return -MATE_SCORE + ply;
        return 0;
    }

    if (depth == 0)
        return quiescence(pos, alpha, beta);

    int best = -INF;
    std::vector<Move> moves = ordered_moves(pos, ply);

    if (moves.empty())
        return 0;

    for (size_t i = 0; i < moves.size(); ++i) {
        const auto& move = moves[i];
        Position child = pos.make_move(move);

        int score;
        bool is_quiet = (move.captured == '.' &&
                         !move.promotion &&
                         !move.is_castle);

        // Late move reduction
        if (depth >= 3 && i >= 3 && is_quiet) {
            score = -negamax(child, depth - 2, -beta, -alpha, ply + 1);
            if (score > alpha) {
                score = -negamax(child, depth - 1, -beta, -alpha, ply + 1);
            }
        } else {
            score = -negamax(child, depth - 1, -beta, -alpha, ply + 1);
        }

        if (score > best)
            best = score;

        if (best > alpha)
            alpha = best;

        if (alpha >= beta) {
            if (is_quiet && ply < 100)
                killer_moves[ply] = move;
            break;
        }
    }

    TTFlag flag = TTFlag::EXACT;
    if (best <= alpha_orig)
        flag = TTFlag::UPPERBOUND;
    else if (best >= beta)
        flag = TTFlag::LOWERBOUND;

    TT[index] = {hash, best, depth, flag};

    return best;
}

std::pair<std::optional<Move>, int> find_best_move(Position& pos, int depth) {
    std::string base_fen = get_base_fen(to_fen(pos));

    // Opening book lookup
    auto book_it = OPENING_BOOK.find(base_fen);
    if (book_it != OPENING_BOOK.end()) {
        std::string book_move_uci = book_it->second;
        std::vector<Move> moves = pos.legal_moves_list();

        for (const auto& move : moves) {
            if (move.uci() == book_move_uci) {
                std::cout << "[" << pos.fullmove_number
                          << "] Bot confidently played book theory: "
                          << book_move_uci << std::endl;
                return {move, 0};
            }
        }
    }

    std::fill(killer_moves.begin(), killer_moves.end(), Move(0, 0));

    std::optional<Move> best_move = std::nullopt;
    int best_score = -INF;

    int alpha = -INF;
    int beta = INF;

    std::vector<Move> moves = ordered_moves(pos, 0);
    if (moves.empty())
        return {std::nullopt, 0};

    auto last_print_time = std::chrono::steady_clock::now();

    for (const auto& move : moves) {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = current_time - last_print_time;

        if (elapsed.count() >= 5.0) {
            std::cout << "[" << pos.fullmove_number
                      << "] Bot actively considering branch: "
                      << move.uci() << "..." << std::endl;
            last_print_time = current_time;
        }

        Position child = pos.make_move(move);
        int score = -negamax(child, depth - 1, -beta, -alpha, 1);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }

        if (score > alpha)
            alpha = score;
    }

    return {best_move, best_score};
}