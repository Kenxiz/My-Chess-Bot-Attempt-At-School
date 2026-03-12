#include "game.h"
#include <iostream>

int main() {
    std::string mode;
    std::cout << "Select game mode (white / black / both / bot): ";
    std::cin >> mode;

    std::string human_side = "none";
    if (mode == "white" || mode == "black" || mode == "both") {
        human_side = mode;
    } else if (mode != "bot") {
        std::cout << "Unrecognized mode. Defaulting to bot self-play.\n";
    }

    std::map<std::string, std::string> headers = {
        {"Event", human_side == "none" ? "Bot Self-Play" : "Human vs Bot"},
        {"Site", "Local Console"},
        {"White", (human_side == "white" || human_side == "both") ? "Human" : "SimpleCppBot"},
        {"Black", (human_side == "black" || human_side == "both") ? "Human" : "SimpleCppBot"}
    };

    std::cout << "\n--- Starting Game! ---\n";
    
    // Depth is currently set to 3 for the bot searches
    GameResult game = simulate_game(100, 5, std::nullopt, headers, human_side);
    
    std::cout << "\n--- Game Over ---" << std::endl;
    std::cout << "Result: " << game.result << " (" << game.reason << ")" << std::endl;
    std::cout << "\nPGN:\n" << game.pgn << std::endl;

    return 0;
}