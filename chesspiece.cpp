/*
STUDENT: DO NOT MODIFY THIS FILE!
*/

#include "chesspiece.hh"
#include <iostream>

ChessPiece::ChessPiece(ChessColor color, PieceType type, string name): color_(color), type_(type), name_(name) {}

ChessColor ChessPiece::get_color() const
{
    return color_;
}

PieceType ChessPiece::get_type() const
{
    return type_;
}

Coord ChessPiece::get_position() const
{
    return position_;
}

void ChessPiece::set_position(Coord pos)
{
    position_ = pos;
}

set <Coord> ChessPiece::check_directions(const vector<pair <int, int>> &directions, const ChessBoard &board) const
{
    set <Coord> moves;
    Coord pos = get_position();
    // Mennään suunnat läpi yksitellen.
    for (const auto& dir : directions) {
        int row = pos.row + dir.first;
        int column = pos.col + dir.second;
        // Tarkistetaan, että ollaan pelilaudan sisällä.
        while (board.coord_in_bounds({row, column})) {
            auto piece = board.get_piece_at({row, column});

            // Jos reitillä on nappula, joka ei ole vastustaja,
            // siihen ruutuun tai sen yli ei voi mennä.
            if (piece && piece->get_color() == get_color()) break;

            moves.insert({row, column});

            // Jos reitillä on vastustajan nappula, se voidaan syödä,
            // mutta sen yli ei voi mennä.
            if ((piece && piece->get_color() != get_color())) break;

            // Kuningas liikkuu vain yhden ruudun.
            if (get_name() == "king") break;

            // Liikutaan ruutuja yksi eteenpäin.
            row += dir.first;
            column += dir.second;
        }
    }
    // Paluuarvona on kaikki koordinaatit, joihin nappula voidaan siirtää.
    return moves;
}

string ChessPiece::get_name() const
{
    return name_;
}
