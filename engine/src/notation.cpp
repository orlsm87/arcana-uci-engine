/*
  Arcana Chess Engine, derived from Stockfish
  Copyright (C) 2004-2026 The Stockfish developers & Arcana Team
  Licensed under GNU GPL v3
*/

#include "notation.h"

#include <cctype>
#include <sstream>
#include <vector>

#include "movegen.h"
#include "position.h"
#include "uci.h"

namespace Stockfish {

namespace {
Language activeLanguage = Language::Spanish;
}

namespace Notation {

Language current_language() {
    return activeLanguage;
}

void set_language(Language lang) {
    activeLanguage = lang;
}

void set_language_from_string(std::string_view langStr) {
    std::string s;
    for (char c : langStr)
        s += char(std::tolower(static_cast<unsigned char>(c)));

    if (s.find("es") != std::string::npos || s.find("span") != std::string::npos)
        set_language(Language::Spanish);
    else if (s.find("en") != std::string::npos || s.find("ing") != std::string::npos)
        set_language(Language::English);
}

char piece_to_char(PieceType pt, Language lang) {
    if (lang == Language::Spanish)
    {
        switch (pt)
        {
            case KNIGHT: return 'C';
            case BISHOP: return 'A';
            case ROOK:   return 'T';
            case QUEEN:  return 'D';
            case KING:   return 'R';
            default:     return '\0';
        }
    }
    else
    {
        switch (pt)
        {
            case KNIGHT: return 'N';
            case BISHOP: return 'B';
            case ROOK:   return 'R';
            case QUEEN:  return 'Q';
            case KING:   return 'K';
            default:     return '\0';
        }
    }
}

std::string move_to_san(Position& pos, Move m, Language lang) {
    if (m == Move::none())
        return "(none)";
    if (m == Move::null())
        return "0000";

    Piece movingPiece = pos.piece_on(m.from_sq());
    PieceType pt      = type_of(movingPiece);
    std::string san;

    // Castling can itself check or mate, so use the common suffix logic.
    if (m.type_of() == CASTLING)
        san = m.to_sq() > m.from_sq() ? "O-O" : "O-O-O";
    else if (pt == PAWN)
    {
        bool isCapture = (m.type_of() == EN_PASSANT)
                      || (pos.piece_on(m.to_sq()) != NO_PIECE)
                      || (file_of(m.from_sq()) != file_of(m.to_sq()));

        if (isCapture)
        {
            san += char('a' + file_of(m.from_sq()));
            san += 'x';
        }

        san += UCIEngine::square(m.to_sq());

        if (m.type_of() == PROMOTION)
        {
            san += '=';
            san += piece_to_char(m.promotion_type(), lang);
        }
    }
    else
    {
        san += piece_to_char(pt, lang);

        // Disambiguation
        bool ambiguous = false;
        bool sameFile  = false;
        bool sameRank  = false;

        for (const auto& other : MoveList<LEGAL>(pos))
        {
            if (other != m && other.to_sq() == m.to_sq()
                && type_of(pos.piece_on(other.from_sq())) == pt)
            {
                ambiguous = true;
                if (file_of(other.from_sq()) == file_of(m.from_sq()))
                    sameFile = true;
                if (rank_of(other.from_sq()) == rank_of(m.from_sq()))
                    sameRank = true;
            }
        }

        if (ambiguous)
        {
            if (!sameFile)
                san += char('a' + file_of(m.from_sq()));
            else if (!sameRank)
                san += char('1' + rank_of(m.from_sq()));
            else
                san += UCIEngine::square(m.from_sq());
        }

        if (pos.piece_on(m.to_sq()) != NO_PIECE)
            san += 'x';

        san += UCIEngine::square(m.to_sq());
    }

    // Check / Checkmate detection
    if (pos.gives_check(m))
    {
        StateInfo st;
        pos.do_move(m, st);
        bool isMate = (MoveList<LEGAL>(pos).size() == 0);
        pos.undo_move(m);

        san += (isMate ? '#' : '+');
    }

    return san;
}

std::string pv_to_san(Position& pos, const std::string& uciMoves, Language lang) {
    std::istringstream iss(uciMoves);
    std::string token;
    std::string result;
    std::vector<StateInfo> states;
    std::vector<Move> appliedMoves;

    states.reserve(64);
    appliedMoves.reserve(64);

    while (iss >> token)
    {
        Move m = UCIEngine::to_move(pos, token);
        if (m == Move::none())
            break;

        std::string san = move_to_san(pos, m, lang);
        if (!result.empty())
            result += " ";
        result += san;

        states.emplace_back();
        pos.do_move(m, states.back());
        appliedMoves.push_back(m);
    }

    // Undo applied moves in reverse order to restore position
    for (int i = int(appliedMoves.size()) - 1; i >= 0; --i)
        pos.undo_move(appliedMoves[i]);

    return result;
}

}  // namespace Notation

}  // namespace Stockfish
