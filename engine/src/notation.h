/*
  Arcana Chess Engine, derived from Stockfish
  Copyright (C) 2004-2026 The Stockfish developers & Arcana Team
  Licensed under GNU GPL v3
*/

#ifndef NOTATION_H_INCLUDED
#define NOTATION_H_INCLUDED

#include <string>
#include <string_view>

#include "types.h"

namespace Stockfish {

class Position;

enum class Language {
    Spanish,
    English
};

namespace Notation {

Language current_language();
void set_language(Language lang);
void set_language_from_string(std::string_view langStr);

// Piece letter in chosen language (e.g. 'C', 'A', 'T', 'D', 'R' in ES, 'N', 'B', 'R', 'Q', 'K' in EN)
char piece_to_char(PieceType pt, Language lang = current_language());

// Convert move in given position to Standard Algebraic Notation (SAN)
// e.g. "g1f3" -> "Cf3" (ES) or "Nf3" (EN)
//      "f1c4" -> "Ac4" (ES) or "Bc4" (EN)
//      "d1h5" -> "Dh5" (ES) or "Qh5" (EN)
//      "h5f7" -> "Dxf7#" (ES) or "Qxf7#" (EN)
std::string move_to_san(Position& pos, Move m, Language lang = current_language());

// Convert a space-separated string of UCI moves (e.g. "e2e4 e7e5 g1f3") to SAN
std::string pv_to_san(Position& pos, const std::string& uciMoves, Language lang = current_language());

}  // namespace Notation

}  // namespace Stockfish

#endif  // #ifndef NOTATION_H_INCLUDED
