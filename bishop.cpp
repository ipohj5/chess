#include "bishop.hh"
#include <map>

Bishop::Bishop(ChessColor col) : ChessPiece(col, BISHOP, "bishop")
{

}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const
{
    // Tarkistetaan liikkumissuunnat
    return check_directions(directionsBishop, board);
}
