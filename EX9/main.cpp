#include <iostream>
#include <limits>

class TicTacToe {
public:
    TicTacToe() : current_player_(1), moves_count_(0) {
        for (int i = 0; i < 9; ++i) {
            board_[i] = static_cast<char>('1' + i);
        }
    }

    void Run() {
        while (true) {
            PrintBoard();
            int pos = ReadMove();
            ApplyMove(pos);

            if (HasWon(CurrentSymbol())) {
                PrintBoard();
                std::cout << "==>Player " << current_player_ << " win\n";
                break;
            }

            if (moves_count_ == 9) {
                PrintBoard();
                std::cout << "==>Game draw\n";
                break;
            }

            SwitchPlayer();
        }
    }

private:
    char board_[9];
    int current_player_;
    int moves_count_;

    char CurrentSymbol() const {
        return (current_player_ == 1) ? 'X' : 'O';
    }

    void SwitchPlayer() {
        current_player_ = (current_player_ == 1) ? 2 : 1;
    }

    bool IsValidMove(int pos) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        char cell = board_[pos - 1];
        return cell != 'X' && cell != 'O';
    }

    int ReadMove() {
        int pos = 0;
        std::cout << "Player " << current_player_
                  << ", 請輸入『1~9』的數字：";

        while (true) {
            if (!(std::cin >> pos)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "請重新輸入下一步\n";
                std::cout << "Player " << current_player_
                          << ", 請輸入『1~9』的數字：";
                continue;
            }

            if (IsValidMove(pos)) {
                return pos;
            }

            std::cout << "請重新輸入下一步\n";
            std::cout << "Player " << current_player_
                      << ", 請輸入『1~9』的數字：";
        }
    }

    void ApplyMove(int pos) {
        board_[pos - 1] = CurrentSymbol();
        ++moves_count_;
    }

    bool HasWon(char sym) const {
        static const int kWinLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // 橫列
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // 直行
            {0, 4, 8}, {2, 4, 6}              // 斜線
        };

        for (int i = 0; i < 8; ++i) {
            if (board_[kWinLines[i][0]] == sym &&
                board_[kWinLines[i][1]] == sym &&
                board_[kWinLines[i][2]] == sym) {
                return true;
            }
        }
        return false;
    }

    void PrintRow(int start_idx) const {
        std::cout << " " << board_[start_idx] << "  |  "
                  << board_[start_idx + 1] << "  |  "
                  << board_[start_idx + 2] << "\n";
    }

    void PrintBoard() const {
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) - Player 2 (O)\n\n";
        PrintRow(0);
        std::cout << "----+-----+----\n";
        PrintRow(3);
        std::cout << "----+-----+----\n";
        PrintRow(6);
        std::cout << "\n";
    }
};

int main() {
    TicTacToe game;
    game.Run();
    return 0;
}
