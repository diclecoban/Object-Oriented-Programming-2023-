#include <iostream>
#include <vector>
using namespace std;

class Pieces;

enum Piece{
    KING,
    QUEEN,
    BISHOP,
    KNIGHT,
    ROOK,
    PAWN,
    EMPTY
};

enum Color{
    Black,
    White,
    Non
};

struct ChessCell {
    Piece piece;
    Color color;
};

class Cell{
private:
    Piece piece;
    Color color;
    int x, y;

public:
    void setSpace() {
        piece.setPieceAndColor(EMPTY, White);
    }

    void setEmpty() {
        piece.setPieceAndColor(EMPTY, White);
    }

    void setPieceAndColor(Piece type, Color color) {
        piece.setPieceAndColor(type, color);
    }

    Piece getPiece() const {
        return piece;
    }

    Color getColor() const {
        return piece.getColor();
    }

    void setX(int _x) { x = _x; }
    void setY(int _y) { y = _y; }
    int getX() const { return x; }
    int getY() const { return y; }

    Cell() : x(0), y(0) {}
};

class ChessBoard{
private:
    Cell square[8][8];
    vector<vector<ChessCell>> board;
    Cell* getSquare(int x, int y) {
        return &square[x][y];
    }

    void setSquare(const Cell& s, int x, int y) {
        square[x][y] = s;
    }

    bool doMove();
    void setBoard();
    bool playGame();
public:
    void PrintBoard();
    ChessBoard(){
        
        board.resize(8, vector<ChessCell>(8, {EMPTY, White}));
        
        board[0] = {{ROOK, Black}, {KNIGHT, Black}, {BISHOP, Black}, {QUEEN, Black}, {KING, Black}, {BISHOP, Black}, {KNIGHT, Black}, {ROOK, Black}};
           board[1] = {{PAWN, Black}, {PAWN, Black}, {PAWN, Black}, {PAWN, Black}, {PAWN, Black}, {PAWN, Black}, {PAWN, Black}, {PAWN, Black}};
           for (int i = 2; i < 6; ++i) {
               board[i] = vector<ChessCell>(8, {EMPTY, White});
           }
           board[6] = {{PAWN, White}, {PAWN, White}, {PAWN, White}, {PAWN, White}, {PAWN, White}, {PAWN, White}, {PAWN, White}, {PAWN, White}};
           board[7] = {{ROOK, White}, {KNIGHT, White}, {BISHOP, White}, {QUEEN, White}, {KING, White}, {BISHOP, White}, {KNIGHT, White}, {ROOK, White}};
        
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
            {
                square[i][j].setX(i);
                square[i][j].setY(j);
            }
       }
    Cell Cell[8][8];
    Color turn;

       bool moveKing(Cell* thisKing, Cell* thatSpace);
       bool moveQueen(Cell* thisQueen, Cell* thatSpace);
       bool moveBishop(Cell* thisBishop, Cell* thatSpace);
       bool moveKnight(Cell* thisKnight, Cell* thatSpace);
       bool moveRook(Cell* thisRook, Cell* thatSpace);
       bool movePawn(Cell* thisPawn, Cell* thatSpace);
       bool makeMove(int x1, int y1, int x2, int y2);
    
};

class Pieces{
public:
    static void PrintPieces(Piece piece,Color color)
    {
        char pieceSymbol;

        switch (piece) {
            case KING:
                pieceSymbol = 'K';
                break;
            case QUEEN:
                pieceSymbol = 'Q';
                break;
            case BISHOP:
                pieceSymbol = 'B';
                break;
            case KNIGHT:
                pieceSymbol = 'N';
                break;
            case ROOK:
                pieceSymbol = 'R';
                break;
            case PAWN:
                pieceSymbol = 'P';
                break;
            case EMPTY:
                pieceSymbol = '.';
                break;
            default:
                pieceSymbol = '?';
        }

        if (color == Black) {
            cout << (char)tolower(pieceSymbol);
        }
        else{
            cout << (char)toupper(pieceSymbol);
        }
    }
private:
    Piece piece;
    Color color;
    int x;
    int y;
    
};

void Cell::setPieceAndColor(Piece p, Color c)
{
    piece = p;
    color = c;

}

void ChessBoard::PrintBoard(){

    
    for(int i=0; i<8; i++)
    {
        cout << i+1 << "|";
        for(int j=0; j<8;j++)
        {
            Pieces::PrintPieces(board[i][j].piece, board[i][j].color);
                            cout << ' ';
        }
        cout << endl;
    }
    cout << "  ---------------" << endl;
    cout << "  a b c d e f g h";
    
}

bool ChessBoard::movePawn(Cell* thisPawn, Cell* thatSpace){
    bool invalid = false;
    int pawnX = thisPawn->getX();
    int pawnY = thisPawn->getY();
    int thatX = thatSpace->getX();
    int thatY = thatSpace->getY();


    if (thisPawn->getColor() == White)
    {

        if (pawnX == thatX && thatY == pawnY + 1 && thatSpace->getColor() == NONE)
        {
            thatSpace->setSpace(thisPawn);
            thisPawn->setEmpty();
            return true;
        }
        else
            if ((pawnX + 1 == thatX || pawnX - 1 == thatX) && pawnY + 1 == thatY  && thatSpace->getColor() == BLACK)
            {
                thatSpace->setSpace(thisPawn);
                thisPawn->setEmpty();
                return true;
            }
            else
                return false;
    }
    else
        if (thisPawn->getColor() == BLACK)
        {
            if (pawnX == thatX && thatY == pawnY - 1 && thatSpace->getColor() == NONE)
            {
                thatSpace->setSpace(thisPawn);
                thisPawn->setEmpty();
                return true;
            }
            else
                if ((pawnX + 1 == thatX || pawnX - 1 == thatX) && pawnY - 1 == thatY  && thatSpace->getColor() == White)
                {
                    thatSpace->setSpace(thisPawn);
                    thisPawn->setEmpty();
                    return true;
                }
                else
                    return false;
        }
        else
            return false;

int main() {
    ChessBoard chess;
    
    chess.printBoard();

    return 0;
}

