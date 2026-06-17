#include "rook.hh"
#include <map>
#include <iostream>

Rook::Rook(ChessColor col) : ChessPiece(col, ROOK, "rook")
{

}

set<Coord> Rook::get_allowed_moves(const ChessBoard &board) const
{
    // Tarkistetaan liikkumissuunnat
    return check_directions(directionsRook, board);
}
