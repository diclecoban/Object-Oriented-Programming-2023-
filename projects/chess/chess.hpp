#include <iostream>
#include <vector>
#include <string>
using namespace std;

enum PieceType { KING, QUEEN, BISHOP, KNIGHT, ROOK, PAWN, EMPTY };
enum Color { WHITE, BLACK, NONE };

struct ChessCell {
    PieceType piece;
    Color color;
};

class Piece
{
private:
    PieceType piece;
    Color color;
    bool hasMoved;
    int x, y;
public:
    static void PrintPieces(PieceType piece,Color color)
    {
        char Piecesymbol;

        switch (piece) {
            case KING:
                Piecesymbol = 'K';
                break;
            case QUEEN:
                Piecesymbol = 'Q';
                break;
            case BISHOP:
                Piecesymbol = 'B';
                break;
            case KNIGHT:
                Piecesymbol = 'N';
                break;
            case ROOK:
                Piecesymbol = 'R';
                break;
            case PAWN:
                Piecesymbol = 'P';
                break;
            case EMPTY:
                Piecesymbol = '.';
                break;
            default:
                Piecesymbol = '?';
        }

        if (color == BLACK) {
            cout << (char)tolower(Piecesymbol);
        }
        else{
            cout << (char)toupper(Piecesymbol);
        }
    }
    void setPieceAndColor(PieceType p, Color c)
    {
       piece = p;
       color = c;
       hasMoved = false;
    }
    PieceType getPiece() const {return piece;}
    Color getColor(){return color;}
    void setX(int _x){
        x = _x;
    }
    void setY(int _y){
        y = _y;
    }
        int getX()
           {
           return x;
           }
        int getY()
           {
          return y;
           }
    bool getHasMoved() const {
           return hasMoved;
       }
    void setHasMoved(bool moved) {
        hasMoved = moved;
    }
    void updateNextCell(Piece* LastPiece){
        color = LastPiece->getColor();
        piece = LastPiece->getPiece();
        hasMoved = true;
    }
    void updateLastCell(){
        piece = EMPTY;
        color = NONE;
    }
    Piece():piece(EMPTY), color(NONE), hasMoved(false), x(0), y(0) {}
};

class ChessBoard
{
private:
    vector<vector<Piece>> board;
    int MoveCounter;
public:
    ChessBoard():MoveCounter(0)
    {
        board.resize(8, vector<Piece>(8, Piece()));
        setBoard();
    }
    void printBoard();
    void setBoard();
    Color getCurrentTurn() const {
        return (MoveCounter % 2 == 0) ? WHITE : BLACK;
    }
        void startGame();
    bool makeMove(const std::string& move);
        bool parseMove(const std::string& move, int& x1, int& y1, int& x2, int& y2);
        bool moveKing(Piece* thisKing, Piece* thatCell);
        bool moveQueen(Piece* thisQueen, Piece* thatCell);
        bool moveBishop(Piece* thisBishop, Piece* thatCell);
        bool moveKnight(Piece* thisKnight, Piece* thatCell);
        bool moveRook(Piece* thisRook, Piece* thatCell);
        bool movePawn(Piece* thisPawn, Piece* thatCell);
        bool isLegal(const std::string& move);
        bool isTurn(Piece* thisPiece);
    Piece* getCell(int x, int y) {return &board[x][y];}
};
