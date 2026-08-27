#include <iostream>
#include <vector>
#include <string>
#include "chess.hpp"
// kendime not: makefile make all ile çalışıyor
using namespace std;

void ChessBoard::printBoard(){

    
    for(int i=0; i<8; i++)
    {
        
        cout << i+1 << "|";
        for(int j=0; j<8;j++)
        {
            Piece::PrintPieces(board[j][i].getPiece(), board[j][i].getColor());
                            cout << ' ';
        }
        cout << endl;
    }
    cout << "  ---------------" << endl;
    cout << "  a b c d e f g h";
    
}

void ChessBoard::setBoard()
{
    board[0][0].setPieceAndColor(ROOK, BLACK);
    board[1][0].setPieceAndColor(KNIGHT, BLACK);
    board[2][0].setPieceAndColor(BISHOP, BLACK);
    board[3][0].setPieceAndColor(QUEEN, BLACK);
    board[4][0].setPieceAndColor(KING, BLACK);
    board[5][0].setPieceAndColor(BISHOP, BLACK);
    board[6][0].setPieceAndColor(KNIGHT, BLACK);
    board[7][0].setPieceAndColor(ROOK, BLACK);

    board[0][7].setPieceAndColor(ROOK, WHITE);
    board[1][7].setPieceAndColor(KNIGHT, WHITE);
    board[2][7].setPieceAndColor(BISHOP, WHITE);
    board[3][7].setPieceAndColor(QUEEN, WHITE);
    board[4][7].setPieceAndColor(KING, WHITE);
    board[5][7].setPieceAndColor(BISHOP, WHITE);
    board[6][7].setPieceAndColor(KNIGHT, WHITE);
    board[7][7].setPieceAndColor(ROOK, WHITE);

    for (int i = 0; i < 8; i++)
    {
        board[i][6].setPieceAndColor(PAWN, WHITE);
        board[i][1].setPieceAndColor(PAWN, BLACK);
    }
    for (int i = 2; i < 6; i++)
    {
        for (int j = 2; j < 6; j++)
            board[j][i].setPieceAndColor(EMPTY, NONE);
    }
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
        {
            board[i][j].setX(i);
            board[i][j].setY(j);
        }
}

bool ChessBoard::parseMove(const std::string& move, int& x1, int& y1, int& x2, int& y2)
{
    if (move.length() != 4) {
        cout << "Invalid move format. Please use algebraic notation (e.g., a2a4)" << endl;
        return false;
    }

    char col1 = move[0];
    char row1 = move[1];
    char col2 = move[2];
    char row2 = move[3];

    if (!((col1 >= 'a' && col1 <= 'h') || (col1 >= 'A' && col1 <= 'H')) ||
        !(row1 >= '1' && row1 <= '8') ||
        !((col2 >= 'a' && col2 <= 'h') || (col2 >= 'A' && col2 <= 'H')) ||
        !(row2 >= '1' && row2 <= '8')) {
        cout << "Invalid move format. Please use algebraic notation (e.g., a2a4)" << endl;
        return false;
    }

    x1 = toupper(col1) - 'A';
    y1 = row1 - '1';
    x2 = toupper(col2) - 'A';
    y2 = row2 - '1';

    return true;
}

bool ChessBoard::isLegal(const std::string& move)
{
    int x1, y1, x2, y2;

    if (!parseMove(move, x1, y1, x2, y2))
    {
        return false;
    }
    
 //   cout << x1 << y1 << x2 << y2 << endl;


    if (x1 < 0 || x1 > 7 || y1 < 0 || y1 > 7 || x2 < 0 || x2 > 7 || y2 < 0 || y2 > 7)
    {
        cout << "This move is out of the board" << endl;
        return false;
    }
    

    Piece* start = getCell(x1, y1);
    Piece* finish = getCell(x2, y2);

    if (start->getColor() == finish->getColor() && finish->getPiece() != EMPTY)
    {
        cout << "Invalid move: You can't land on your own piece" << endl;
        return false;
    }

    switch (start->getPiece())
    {
    case KING: return moveKing(start, finish);
        break;
    case QUEEN: return moveQueen(start, finish);
        break;
    case KNIGHT: return moveKnight(start, finish);
        break;
    case BISHOP: return moveBishop(start, finish);
        break;
    case ROOK: return moveRook(start, finish);
        break;
    case PAWN: return movePawn(start, finish);
        break;
    case EMPTY: cout << "You do not have a piece there" << endl;  return false;
        break;
    default: cerr << "Something went wrong in the switch statement in makeMove()" << endl;
        break;
    }
    return false;
}

bool ChessBoard::movePawn(Piece* thisPawn, Piece* thatCell)
{
    Color currentTurn = getCurrentTurn();
    
    int pawnX = thisPawn->getX();
    int pawnY = thisPawn->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();

    if (thisPawn->getColor() != currentTurn)
    {
        cout << "It's not the turn for this pawn's color." << endl;
        return false;
    }
    else
    {
        if (thisPawn->getHasMoved()) // Daha önce hareket ettirilmiş
        {
            if (thisPawn->getColor() == WHITE)
            {
                if ((pawnX == thatX && pawnY == thatY + 1 && thatCell->getPiece() == EMPTY))
                {
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                else if ((pawnX == thatX + 1 && pawnY == thatY + 1 && thatCell->getColor() != thisPawn->getColor()) || (pawnX == thatX - 1 && pawnY == thatY + 1 && thatCell->getColor() != thisPawn->getColor()))
                {
                    cout << "Congrats! You ate that piece!" << endl;
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
            }
            else if (thisPawn->getColor() == BLACK)
            {
                if ((pawnX == thatX && pawnY == thatY - 1 && thatCell->getPiece() == EMPTY))
                {
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                else if ((pawnX == thatX + 1 && pawnY == thatY - 1 && thatCell->getColor() != thisPawn->getColor()) || (pawnX == thatX - 1 && pawnY == thatY - 1 && thatCell->getColor() != thisPawn->getColor()))
                {
                    cout << "Congrats! You ate that piece!" << endl;
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
            }
        }
        else if (!(thisPawn->getHasMoved()))
        {
            if (thisPawn->getColor() == WHITE)
            {
                if ((pawnX == thatX && pawnY == thatY + 1 && thatCell->getPiece() == EMPTY) ||
                    (pawnX == thatX && pawnY == thatY + 2 && thatCell->getPiece() == EMPTY))
                {
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                else if ((pawnX == thatX + 1 && pawnY == thatY + 1 && thatCell->getColor() != thisPawn->getColor()) || (pawnX == thatX - 1 && pawnY == thatY + 1 && thatCell->getColor() != thisPawn->getColor()))
                {
                    cout << "Congrats! You ate that piece!" << endl;
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
            }
            else if (thisPawn->getColor() == BLACK)
            {
                if ((pawnX == thatX && pawnY == thatY - 1 && thatCell->getPiece() == EMPTY) ||
                    (pawnX == thatX && pawnY == thatY - 2 && thatCell->getPiece() == EMPTY))
                {
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                else if ((pawnX == thatX + 1 && pawnY == thatY - 1 && thatCell->getColor() != thisPawn->getColor()) || (pawnX == thatX - 1 && pawnY == thatY - 1 && thatCell->getColor() != thisPawn->getColor()))
                {
                    cout << "Congrats! You ate that piece!" << endl;
                    thatCell->updateNextCell(thisPawn);
                    thisPawn->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
            }
        }
    }
    return false;
}

bool ChessBoard::moveRook(Piece* thisRook, Piece* thatCell)
{
    Color currentTurn = getCurrentTurn();
    
    int rookX = thisRook->getX();
    int rookY = thisRook->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();

    if (thisRook->getColor() != currentTurn)
    {
        cout << "It's not the turn for this rook's color." << endl;
        return false;
    }
       else
       {
           if(rookX == thatX) // it means that it's going up or down.
           {
               if(rookY < thatY) //going down
               {
                   for(int i = rookY + 1; i < thatY; i++)
                   {
                       if(board[rookX][i].getPiece() != EMPTY)
                       {
                           cout << "You can't move there is a piece on your way." << endl;
                           return false;
                       }
                       else if(thatCell->getColor() != thisRook->getColor())
                       {
                           cout << "Congrats you ate that piece." << endl;
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                       else
                       {
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                   }
               }
               else if(rookY > thatY) // going up
               {
                   for(int i = rookY - 1; i > thatY; i--)
                   {
                       if(board[rookX][i].getPiece() != EMPTY)
                       {
                           cout << "You can't move there is a piece on your way." << endl;
                           return false;
                       }
                       else if(thatCell->getColor() != thisRook->getColor())
                       {
                           cout << "Congrats you ate that piece." << endl;
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                       else
                       {
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                   }
               }
           }
           else if(rookY == thatY)
           {
               if(rookX < thatX) // going right
               {
                   for(int i = rookX + 1; i < thatX; i++)
                   {
                       if(board[i][rookY].getPiece() != EMPTY)
                       {
                           cout << "You can't move there is a piece on your way." << endl;
                           return false;
                       }
                       else if(thatCell->getColor() != thisRook->getColor())
                       {
                           cout << "Congrats you ate that piece." << endl;
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                       else
                       {
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                   }
               }
               else if(rookX > thatX) // going left
               {
                   for(int i = rookX - 1; i > thatX; i--)
                   {
                       if(board[i][rookY].getPiece() != EMPTY)
                       {
                           cout << "You can't move there is a piece on your way." << endl;
                           return false;
                       }
                       else if(thatCell->getColor() != thisRook->getColor())
                       {
                           cout << "Congrats you ate that piece." << endl;
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                       else
                       {
                           thatCell->updateNextCell(thisRook);
                           thisRook->updateLastCell();
                           ++MoveCounter;
                           return true;
                       }
                   }
               }
           }
       }
    return false;
}

bool ChessBoard::moveBishop(Piece* thisBishop, Piece* thatCell)
{
    
    Color currentTurn = getCurrentTurn();
    
    int bishopX = thisBishop->getX();
    int bishopY = thisBishop->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();
    
    if (thisBishop->getColor() != currentTurn)
    {
        cout << "It's not the turn for this bishop's color." << endl;
        return false;
    }
    if (abs(thatX - bishopX) == abs(thatY - bishopY)) //diognial checks
       {
           int dx = (thatX > bishopX) ? 1 : -1;
           int dy = (thatY > bishopY) ? 1 : -1;

           for (int i = 1; i < abs(thatX - bishopX); ++i)
           {
               if (board[bishopX + i * dx][bishopY + i * dy].getPiece() != EMPTY)
               {
                   cout << "You can't move, there is a piece on your way." << endl;
                   return false;
               }
           }

           
           if (thatCell->getPiece() == EMPTY || thatCell->getColor() != thisBishop->getColor())
           {
               cout << "Move successful!" << endl;
               thatCell->updateNextCell(thisBishop);
               thisBishop->updateLastCell();
               ++MoveCounter;
               return true;
           }
           else
           {
               cout << "You can't move there is a piece of your own color." << endl;
               return false;
           }
       }
       else
       {
           cout << "Invalid bishop move." << endl;
           return false;
       }
    return false;
}

bool ChessBoard::moveKnight(Piece* thisKnight, Piece* thatCell)
{
    
    Color currentTurn = getCurrentTurn();
    
    int knightX = thisKnight->getX();
    int knightY = thisKnight->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();
    
    if (thisKnight->getColor() != currentTurn)
    {
        cout << "It's not the turn for this knight's color." << endl;
        return false;
    }
    else
    {
        if ((abs(knightX - thatX) == 2 && abs(knightY - thatY) == 1 || abs(knightX - thatX) == 1 && abs(knightY - thatY) == 2) && thatCell->getPiece() == EMPTY)
        {
            cout << "Move successful!" << endl;
            thatCell->updateNextCell(thisKnight);
            thisKnight->updateLastCell();
            ++MoveCounter;
            return true;
        }
        else if((abs(knightX - thatX) == 2 && abs(knightY - thatY) == 1 || abs(knightX - thatX) == 1 && abs(knightY - thatY) == 2) && thatCell->getColor() != thisKnight->getColor())
        {
            cout << "Congrats you ate that piece!" << endl;
            thatCell->updateNextCell(thisKnight);
            thisKnight->updateLastCell();
            ++MoveCounter;
            return true;
        }
    }
    return false;
}

bool ChessBoard::moveQueen(Piece* thisQueen, Piece* thatCell)
{
    Color currentTurn = getCurrentTurn();
    
    int queenX = thisQueen->getX();
    int queenY = thisQueen->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();
    
    if (thisQueen->getColor() != currentTurn)
    {
        cout << "It's not the turn for this queen's color." << endl;
        return false;
    }
    if (abs(thatX - queenX) == abs(thatY - queenY)) //diognial checks
       {
           int dx = (thatX > queenX) ? 1 : -1;
           int dy = (thatY > queenY) ? 1 : -1;

           for (int i = 1; i < abs(thatX - queenX); ++i)
           {
               if (board[queenX + i * dx][queenY + i * dy].getPiece() != EMPTY)
               {
                   cout << "You can't move, there is a piece on your way." << endl;
                   return false;
               }
           }
           if (thatCell->getPiece() == EMPTY || thatCell->getColor() != thisQueen->getColor())
           {
               cout << "Move successful!" << endl;
               thatCell->updateNextCell(thisQueen);
               thisQueen->updateLastCell();
               ++MoveCounter;
               return true;
           }
           else
           {
               cout << "You can't move there is a piece of your own color." << endl;
               return false;
           }
       }
    
    if(queenX == thatX) // it means that it's going up or down.
    {
        if(queenY < thatY) //going down
        {
            for(int i = queenY + 1; i < thatY; i++)
            {
                if(board[queenX][i].getPiece() != EMPTY)
                {
                    cout << "You can't move there is a piece on your way." << endl;
                    return false;
                }
                else if(thatCell->getColor() != thisQueen->getColor())
                {
                    cout << "Congrats you ate that piece." << endl;
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
            }
        }
        else if (queenY > thatY) // going up
        {
            for (int i = queenY - 1; i > thatY; i--)
            {
                if (board[queenX][i].getPiece() != EMPTY)
                {
                    cout << "You can't move there is a piece on your way." << endl;
                    return false;
                }
                else if (thatCell->getColor() != thisQueen->getColor())
                {
                    cout << "Congrats you ate that piece." << endl;
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
            }

            // If the loop completes without returning, it means the move is valid
            thatCell->updateNextCell(thisQueen);
            thisQueen->updateLastCell();
            ++MoveCounter;
            return true;
        }    }
    else if(queenY == thatY)
    {
        if(queenX < thatX) // going right
        {
            for(int i = queenX + 1; i < thatX; i++)
            {
                if(board[i][queenY].getPiece() != EMPTY)
                {
                    cout << "You can't move there is a piece on your way." << endl;
                    return false;
                }
                else if(thatCell->getColor() != thisQueen->getColor())
                {
                    cout << "Congrats you ate that piece." << endl;
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
            }
        }
        else if(queenX > thatX) // going left
        {
            for(int i = queenX - 1; i > thatX; i--)
            {
                if(board[i][queenY].getPiece() != EMPTY)
                {
                    cout << "You can't move there is a piece on your way." << endl;
                    return false;
                }
                else if(thatCell->getColor() != thisQueen->getColor())
                {
                    cout << "Congrats you ate that piece." << endl;
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
                }
                    thatCell->updateNextCell(thisQueen);
                    thisQueen->updateLastCell();
                    ++MoveCounter;
                    return true;
            }
        }
    }
    
    return false;
}

bool ChessBoard::moveKing(Piece* thisKing, Piece* thatCell)
{
    
    int kingX = thisKing->getX();
    int kingY = thisKing->getY();
    int thatX = thatCell->getX();
    int thatY = thatCell->getY();
    
    if (thisKing->getColor() != getCurrentTurn())
    {
        cout << "It's not the turn for this king's color." << endl;
        return false;
    }
    else
    {
        if ((kingX == thatX && abs(kingY - thatY) == 1) || (kingY == thatY && abs(kingX - thatX) == 1))
        {
            if (thatCell->getPiece() == EMPTY || thatCell->getColor() != thisKing->getColor())
            {
                thatCell->updateNextCell(thisKing);
                thisKing->updateLastCell();
                ++MoveCounter;
                return true;
            }
        }
        if(abs(kingX - thatX) == 1 && abs(kingY - thatY) == 1)
        {
            if (thatCell->getPiece() == EMPTY || thatCell->getColor() != thisKing->getColor())
            {
                thatCell->updateNextCell(thisKing);
                thisKing->updateLastCell();
                ++MoveCounter;
                return true;
            }
        }
    }
    return false;
}

void ChessBoard::startGame()
{
    setBoard();
    printBoard();

    while (true)
    {
        cout << "\nCurrent turn: " << (getCurrentTurn() == WHITE ? "White" : "Black") << endl;
        cout << "Enter your move (e.g., a2a4): ";
        
        string move;
        cin >> move;

        if (move == "exit") {
            cout << "Game over." << endl;
            break;
        }

        if (isLegal(move)) {
            printBoard();
        }
        else
        {
            printBoard();
            cout << endl;
            cout << "illegal move";
        }
    }
}

