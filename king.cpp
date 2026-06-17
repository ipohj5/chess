#include "king.hh"

King::King(ChessColor col) : ChessPiece(col, KING, "king")
{

}

set<Coord> King::get_allowed_moves(const ChessBoard &board) const
{
    // Tarkistetaan liikkumissuunnat
    return check_directions(directionsQueenKing, board);
}
