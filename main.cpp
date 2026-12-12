
#include <iostream>
using namespace std;

class Board {
   private:
    char cells[9];

   public:
    Board() { reset(); }

    void reset() {
        for (int i = 0; i < 9; i++) cells[i] = ' ';
    }

    bool isValidMove(int pos) {
        return pos >= 0 && pos < 9 && cells[pos] == ' ';
    }

    void placeMark(int pos, char mark) {
        if (isValidMove(pos)) cells[pos] = mark;
    }

    void removeMark(int pos) {
        if (pos >= 0 && pos < 9) cells[pos] = ' ';
    }

    bool isFull() {
        for (int i = 0; i < 9; i++) {
            if (cells[i] == ' ') return false;
        }
        return true;
    }

    bool hasWinner(char mark) {
        int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
                           {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

        for (int i = 0; i < 8; i++) {
            if (cells[lines[i][0]] == mark && cells[lines[i][1]] == mark &&
                cells[lines[i][2]] == mark)
                return true;
        }

        return false;
    }

    void display() {
        for (int i = 0; i < 9; i++) {
            if (cells[i] == ' ')
                cout << i + 1;
            else
                cout << cells[i];

            if (i % 3 != 2)
                cout << " | ";
            else if (i != 8)
                cout << "\n---+---+---\n";
        }
        cout << "\n\n";
    }
};

class Strategy {
   public:
    virtual int pickMove(Board& board, char aiMark, char humanMark) = 0;
    virtual ~Strategy() {}
};

class EasyStrategy : public Strategy {
   public:
    int pickMove(Board& board, char aiMark, char humanMark) {
        for (int i = 0; i < 9; i++) {
            if (board.isValidMove(i)) return i;
        }
        return 0;
    }
};

class MediumStrategy : public Strategy {
   public:
    int pickMove(Board& board, char aiMark, char humanMark) {
        for (int i = 0; i < 9; i++) {
            if (board.isValidMove(i)) {
                board.placeMark(i, aiMark);
                bool win = board.hasWinner(aiMark);
                board.removeMark(i);
                if (win) return i;
            }
        }

        for (int i = 0; i < 9; i++) {
            if (board.isValidMove(i)) {
                board.placeMark(i, humanMark);
                bool block = board.hasWinner(humanMark);
                board.removeMark(i);
                if (block) return i;
            }
        }

        for (int i = 0; i < 9; i++) {
            if (board.isValidMove(i)) return i;
        }
        return 0;
    }
};

class HardStrategy : public Strategy {
   private:
    int minimax(Board& board, int depth, bool isMax, char aiMark,
                char humanMark) {
        if (board.hasWinner(aiMark)) return 10 - depth;
        if (board.hasWinner(humanMark)) return depth - 10;
        if (board.isFull()) return 0;

        if (isMax) {
            int best = -100;
            for (int i = 0; i < 9; i++) {
                if (board.isValidMove(i)) {
                    board.placeMark(i, aiMark);
                    int score =
                        minimax(board, depth + 1, false, aiMark, humanMark);
                    board.removeMark(i);
                    if (score > best) best = score;
                }
            }
            return best;
        } else {
            int best = 100;
            for (int i = 0; i < 9; i++) {
                if (board.isValidMove(i)) {
                    board.placeMark(i, humanMark);
                    int score =
                        minimax(board, depth + 1, true, aiMark, humanMark);
                    board.removeMark(i);
                    if (score < best) best = score;
                }
            }
            return best;
        }
    }

   public:
    int pickMove(Board& board, char aiMark, char humanMark) {
        int bestScore = -100;
        int bestMove = 0;

        for (int i = 0; i < 9; i++) {
            if (board.isValidMove(i)) {
                board.placeMark(i, aiMark);
                int score = minimax(board, 0, false, aiMark,

                                    humanMark);
                board.removeMark(i);
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i;
                }
            }
        }
        return bestMove;
    }
};

class Player {
   private:
    char symbol;

   public:
    Player(char s) { symbol = s; }

    char getSymbol() { return symbol; }

    virtual int getMove(Board& board, char oppSymbol) = 0;
    virtual ~Player() {}
};

class HumanPlayer : public Player {
   public:
    HumanPlayer(char s) : Player(s) {}

    int getMove(Board& board, char oppSymbol) {
        int pos;
        while (true) {
            cout << "Player (" << getSymbol() << ") choose a cell (1-9): ";
            cin >> pos;

            if (board.isValidMove(pos - 1)) return pos - 1;

            cout << "Invalid move! Try again.\n";
        }
    }
};

class ComputerPlayer : public Player {
   private:
    Strategy* strategy;

   public:
    ComputerPlayer(char s, Strategy* st) : Player(s) { strategy = st; }

    int getMove(Board& board, char oppSymbol) {
        int move = strategy->pickMove(board, getSymbol(), oppSymbol);
        cout << "Computer (" << getSymbol() << ") chose cell " << move + 1
             << "\n";
        return move;
    }
};

class Game {
   private:
    Board board;
    Player* players[2];
    int score[2];
    int draws;

   public:
    Game() {
        score[0] = 0;
        score[1] = 0;
        draws = 0;
    }

    void run() {
        int mode;
        cout << "=== Tic Tac Toe ===\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "Choose mode: ";
        cin >> mode;

        char sym1;
        cout << "Choose your symbol (X or O): ";
        cin >> sym1;
        if (sym1 == 'x') sym1 = 'X';
        if (sym1 == 'o') sym1 = 'O';
        if (sym1 != 'X' && sym1 != 'O') sym1 = 'X';
        char sym2 = (sym1 == 'X') ? 'O' : 'X';

        int starter;
        cout << "Who moves first? (1 = Player 1, 2 = Player 2 / Computer): ";
        cin >> starter;
        int firstIndex = (starter == 2) ? 1 : 0;

        HumanPlayer p1(sym1);
        HumanPlayer p2(sym2);

        EasyStrategy easy;
        MediumStrategy medium;
        HardStrategy hard;
        Strategy* chosenStrategy = &hard;

        if (mode == 2) {
            int diff;
            cout << "Difficulty (1 = Easy, 2 = Medium, 3 = Hard): ";
            cin >> diff;
            if (diff == 1)
                chosenStrategy = &easy;
            else if (diff == 2)
                chosenStrategy = &medium;
            else
                chosenStrategy = &hard;
        }

        ComputerPlayer computer(sym2, chosenStrategy);

        players[0] = &p1;
        if (mode == 1)
            players[1] = &p2;
        else
            players[1] = &computer;

        char again = 'y';
        while (again == 'y' || again == 'Y') {
            board.reset();
            int current = firstIndex;

            while (true) {
                board.display();

                char oppSym = players[1 - current]->getSymbol();
                int pos = players[current]->getMove(board, oppSym);

                board.placeMark(pos, players[current]->getSymbol());

                if (board.hasWinner(players[current]->getSymbol())) {
                    board.display();
                    cout << "Player " << players[current]->getSymbol()
                         << " wins!\n";
                    score[current]++;
                    break;
                }

                if (board.isFull()) {
                    board.display();
                    cout << "It's a draw!\n";
                    draws++;
                    break;
                }

                current = 1 - current;
            }

            cout << "Score -> P1: " << score[0] << " | P2/CPU: " << score[1]
                 << " | Draws: " << draws << "\n";
            cout << "Play again? (y/n): ";
            cin >> again;

            if (again == 'y' || again == 'Y') {
                char rst;
                cout << "Reset score? (y/n): ";
                cin >> rst;
                if

                    (rst == 'y' || rst == 'Y') {
                    score[0] = 0;
                    score[1] = 0;
                    draws = 0;
                }
            }
        }
    }
};

int main() {
    Game game;
    game.run();

    return 0;
}