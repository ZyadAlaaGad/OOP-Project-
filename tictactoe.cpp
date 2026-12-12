#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

// ================= INPUT HELPER =================

// Reads an integer safely. Returns false on end-of-input (EOF).
bool readInt(int &x) {
    while (!(cin >> x)) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, enter a number: ";
    }
    return true;
}

// ================= BOARD =================

class Board {
private:
    char cells[3][3];

public:
    Board() {
        reset();
    }

    void reset() {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                cells[i][j] = '-';
    }

    void display() const {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++)
                cout << cells[i][j] << " ";
            cout << endl;
        }
        cout << endl;
    }

    bool makeMove(int row, int col, char symbol) {
        if (row >= 0 && row < 3 &&
            col >= 0 && col < 3 &&
            cells[row][col] == '-') {
            cells[row][col] = symbol;
            return true;
        }
        return false;
    }

    // Used by minimax to undo a move
    void clearCell(int row, int col) {
        if (row >= 0 && row < 3 && col >= 0 && col < 3)
            cells[row][col] = '-';
    }

    bool isEmpty(int row, int col) const {
        return row >= 0 && row < 3 &&
               col >= 0 && col < 3 &&
               cells[row][col] == '-';
    }

    bool checkWinner(char s) const {
        for (int i = 0; i < 3; i++) {
            if (cells[i][0] == s && cells[i][1] == s && cells[i][2] == s)
                return true;
            if (cells[0][i] == s && cells[1][i] == s && cells[2][i] == s)
                return true;
        }

        if (cells[0][0] == s && cells[1][1] == s && cells[2][2] == s)
            return true;
        if (cells[0][2] == s && cells[1][1] == s && cells[2][0] == s)
            return true;

        return false;
    }

    bool checkDraw() const {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (cells[i][j] == '-')
                    return false;
        return true;
    }
};

// ================= STRATEGY =================

class Strategy {
public:
    virtual void getMove(Board &b, int &r, int &c, char symbol) = 0;
    virtual ~Strategy() {}
};

class RandomStrategy : public Strategy {
public:
    void getMove(Board &b, int &r, int &c, char symbol) override {
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (!b.isEmpty(r, c));
    }
};

class MinimaxStrategy : public Strategy {
private:
    int minimax(Board &b, bool isMax, char computer, char human, int depth) {
        if (b.checkWinner(computer)) return 10 - depth;
        if (b.checkWinner(human)) return depth - 10;
        if (b.checkDraw()) return 0;

        int best = isMax ? -1000 : 1000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (b.isEmpty(i, j)) {
                    char s = isMax ? computer : human;
                    b.makeMove(i, j, s);

                    int score = minimax(b, !isMax, computer, human, depth + 1);

                    b.clearCell(i, j);

                    best = isMax ? max(best, score) : min(best, score);
                }
            }
        }

        return best;
    }

public:
    void getMove(Board &b, int &r, int &c, char symbol) override {
        char human = (symbol == 'X') ? 'O' : 'X';
        int bestScore = -1000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (b.isEmpty(i, j)) {
                    b.makeMove(i, j, symbol);

                    int score = minimax(b, false, symbol, human, 1);

                    b.clearCell(i, j);

                    if (score > bestScore) {
                        bestScore = score;
                        r = i;
                        c = j;
                    }
                }
            }
        }
    }
};

// Medium: plays smart half of the time, random otherwise
class MediumStrategy : public Strategy {
private:
    RandomStrategy rnd;
    MinimaxStrategy mm;

public:
    void getMove(Board &b, int &r, int &c, char symbol) override {
        if (rand() % 2)
            mm.getMove(b, r, c, symbol);
        else
            rnd.getMove(b, r, c, symbol);
    }
};

// ================= PLAYER =================

class Player {
protected:
    string name;
    char symbol;

public:
    Player(string n, char s) : name(n), symbol(s) {}

    virtual void makeMove(Board &b) = 0;
    virtual ~Player() {}

    char getSymbol() const { return symbol; }
    string getName() const { return name; }
};

class HumanPlayer : public Player {
public:
    HumanPlayer(string n, char s) : Player(n, s) {}

    void makeMove(Board &b) override {
        int r, c;

        while (true) {
            cout << name << " (" << symbol << ")"
                 << " Enter row and column (1-3): ";

            if (!readInt(r) || !readInt(c)) {
                cout << "\nInput closed. Exiting.\n";
                exit(0);
            }

            if (b.makeMove(r - 1, c - 1, symbol))
                break;

            cout << "Invalid move! Try again.\n";
        }
    }
};

class ComputerPlayer : public Player {
private:
    Strategy *strategy;

    // Prevent copying (the class owns a raw pointer)
    ComputerPlayer(const ComputerPlayer &) = delete;
    ComputerPlayer &operator=(const ComputerPlayer &) = delete;

public:
    ComputerPlayer(string n, char s, Strategy *st)
        : Player(n, s), strategy(st) {}

    void makeMove(Board &b) override {
        int r = 0, c = 0;

        strategy->getMove(b, r, c, symbol);
        b.makeMove(r, c, symbol);

        cout << "Computer chose: " << r + 1 << " " << c + 1 << endl;
    }

    ~ComputerPlayer() {
        delete strategy;
    }
};

// ================= GAME =================

class Game {
private:
    Board board;
    int xWins = 0;
    int oWins = 0;
    int draws = 0;

public:
    void displayScore() const {
        cout << "\n===== SCORE =====\n";
        cout << "X Wins: " << xWins << endl;
        cout << "O Wins: " << oWins << endl;
        cout << "Draws: " << draws << endl;
    }

    void playRound(Player *p1, Player *p2) {
        board.reset();
        Player *current = p1;

        while (true) {
            board.display();

            current->makeMove(board);

            if (board.checkWinner(current->getSymbol())) {
                board.display();
                cout << current->getName() << " Wins!\n";

                if (current->getSymbol() == 'X')
                    xWins++;
                else
                    oWins++;

                break;
            }

            if (board.checkDraw()) {
                board.display();
                cout << "Game Draw!\n";
                draws++;
                break;
            }

            current = (current == p1) ? p2 : p1;
        }
    }

    void resetScore() {
        xWins = 0;
        oWins = 0;
        draws = 0;
    }
};

// ================= MAIN =================

int main() {
    srand(static_cast<unsigned>(time(0)));

    Game game;
    int choice;

    do {
        cout << "\n===== TIC TAC TOE =====\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. Show Score\n";
        cout << "4. Reset Score\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        if (!readInt(choice)) break;

        if (choice == 1) {
            HumanPlayer p1("Player 1", 'X');
            HumanPlayer p2("Player 2", 'O');

            game.playRound(&p1, &p2);
        }
        else if (choice == 2) {
            int level;

            cout << "1. Easy\n";
            cout << "2. Medium\n";
            cout << "3. Hard\n";
            cout << "Choose level: ";

            if (!readInt(level)) break;

            Strategy *st = nullptr;

            if (level == 1)
                st = new RandomStrategy();
            else if (level == 2)
                st = new MediumStrategy();
            else if (level == 3)
                st = new MinimaxStrategy();
            else {
                cout << "Invalid level!\n";
                continue;
            }

            HumanPlayer p1("Player", 'X');
            ComputerPlayer p2("Computer", 'O', st);

            game.playRound(&p1, &p2);
        }
        else if (choice == 3) {
            game.displayScore();
        }
        else if (choice == 4) {
            game.resetScore();
            cout << "Score Reset!\n";
        }
        else if (choice != 0) {
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
