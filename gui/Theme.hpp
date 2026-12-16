#pragma once
// Central colour palette and stylesheet so the look can be tweaked in one place.

#include <QColor>
#include <QString>

#include "Types.hpp"

namespace theme {

inline const QColor kX{0x25, 0x63, 0xEB};        // blue
inline const QColor kO{0xE5, 0x48, 0x4D};        // coral red
inline const QColor kTile{0xF1, 0xF4, 0xF9};
inline const QColor kTileHover{0xE4, 0xEC, 0xFB};
inline const QColor kTileWin{0xDC, 0xFC, 0xE7};
inline const QColor kWinLine{0x16, 0xA3, 0x4A};
inline const QColor kBoardBg{0xFF, 0xFF, 0xFF};

[[nodiscard]] inline QColor colorFor(ttt::Symbol s) { return s == ttt::Symbol::X ? kX : kO; }

[[nodiscard]] inline QString styleSheet() {
    return QStringLiteral(R"(
QWidget#root { background: #EEF2F7; }
QFrame#card { background: #FFFFFF; border: 1px solid #E3E8EF; border-radius: 18px; }
QLabel { color: #1F2937; }
QLabel#title { font-size: 24px; font-weight: 800; color: #111827; }
QLabel#subtitle { font-size: 12px; color: #6B7280; }
QLabel#fieldLabel { font-weight: 600; color: #374151; }
QLabel#fieldLabel:disabled { color: #9CA3AF; }
QLabel#status { font-size: 18px; font-weight: 700; }

QRadioButton { spacing: 6px; color: #1F2937; }


QPushButton#segment {
    background: #F3F4F6; border: 1px solid #E5E7EB; color: #374151;
    padding: 6px 16px; border-radius: 8px; font-weight: 600; min-width: 56px;
}
QPushButton#segment:hover { background: #E8EEFC; }
QPushButton#segment:checked { background: #2563EB; border-color: #2563EB; color: #FFFFFF; }
QPushButton#segment:disabled { color: #C4C9D2; background: #F9FAFB; border-color: #EEF0F3; }
QPushButton#segment:checked:disabled { background: #BFD0F5; border-color: #BFD0F5; color: #FFFFFF; }

QPushButton#primary {
    background: #2563EB; color: #FFFFFF; border: none; border-radius: 10px;
    padding: 11px; font-weight: 700; font-size: 14px;
}
QPushButton#primary:hover { background: #1D4ED8; }
QPushButton#primary:pressed { background: #1E40AF; }
QPushButton#secondary {
    background: #F3F4F6; color: #111827; border: 1px solid #E5E7EB; border-radius: 10px;
    padding: 11px; font-weight: 700; font-size: 14px;
}
QPushButton#secondary:hover { background: #E5E7EB; }

QFrame#chip { background: #F8FAFC; border: 1px solid #E5E7EB; border-radius: 12px; }
QLabel#chipValue { font-size: 24px; font-weight: 800; }
QLabel#chipName { font-size: 12px; color: #6B7280; }
)");
}

}  // namespace theme
