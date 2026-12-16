#include "BoardWidget.hpp"

#include <QEasingCurve>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>

#include "Theme.hpp"

namespace {
constexpr qreal kGap = 10.0;      // space between tiles
constexpr qreal kPadding = 12.0;  // space around the tiles
constexpr qreal kRadius = 14.0;   // tile corner radius
}  // namespace

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent) {
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    markAnim_.setDuration(260);
    markAnim_.setStartValue(0.0);
    markAnim_.setEndValue(1.0);
    markAnim_.setEasingCurve(QEasingCurve::OutCubic);
    connect(&markAnim_, &QVariantAnimation::valueChanged, this, [this](const QVariant& v) {
        markProgress_ = v.toReal();
        update();
    });

    // Starts below 0 so the line waits until the last mark has been drawn.
    winAnim_.setDuration(750);
    winAnim_.setStartValue(-0.45);
    winAnim_.setEndValue(1.0);
    winAnim_.setEasingCurve(QEasingCurve::OutCubic);
    connect(&winAnim_, &QVariantAnimation::valueChanged, this, [this](const QVariant& v) {
        winProgress_ = std::clamp(v.toReal(), 0.0, 1.0);
        update();
    });
}

void BoardWidget::setState(const ttt::Board& board, std::optional<ttt::Move> lastMove,
                           bool interactive, ttt::Symbol toMove) {
    const bool newMark = board.moveCount() > board_.moveCount() && lastMove.has_value();
    const bool newWin = board.checkWinner().has_value() && !board_.checkWinner().has_value();

    board_ = board;
    lastMove_ = lastMove;
    interactive_ = interactive;
    toMove_ = toMove;
    setCursor(interactive ? Qt::PointingHandCursor : Qt::ArrowCursor);

    if (newMark) {
        markAnim_.stop();
        markProgress_ = 0.0;
        markAnim_.start();
    } else if (board.moveCount() == 0) {
        markAnim_.stop();
        markProgress_ = 1.0;
    }
    if (newWin) {
        winAnim_.stop();
        winProgress_ = 0.0;
        winAnim_.start();
    } else if (!board.checkWinner()) {
        winAnim_.stop();
        winProgress_ = 1.0;
    }
    update();
}

QRectF BoardWidget::boardRect() const {
    const qreal side = std::min(width(), height());
    return {(width() - side) / 2.0, (height() - side) / 2.0, side, side};
}

QRectF BoardWidget::cellRect(int row, int col) const {
    const QRectF b = boardRect().adjusted(kPadding, kPadding, -kPadding, -kPadding);
    const qreal tile = (b.width() - 2 * kGap) / 3.0;
    return {b.left() + col * (tile + kGap), b.top() + row * (tile + kGap), tile, tile};
}

std::optional<ttt::Move> BoardWidget::cellAt(const QPointF& pos) const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (cellRect(r, c).contains(pos)) {
                return ttt::Move{r, c};
            }
        }
    }
    return std::nullopt;
}

void BoardWidget::drawMark(QPainter& p, const QRectF& cell, ttt::Symbol symbol, qreal progress,
                           qreal opacity) const {
    if (progress <= 0.0) {
        return;
    }
    const qreal inset = cell.width() * 0.24;
    const QRectF r = cell.adjusted(inset, inset, -inset, -inset);
    QColor color = theme::colorFor(symbol);
    color.setAlphaF(static_cast<float>(opacity));

    QPen pen(color, std::max<qreal>(6.0, cell.width() * 0.085), Qt::SolidLine, Qt::RoundCap);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    if (symbol == ttt::Symbol::X) {
        // Stroke 1 during the first half of the animation, stroke 2 during the second.
        const qreal a = std::clamp(progress * 2.0, 0.0, 1.0);
        const qreal b = std::clamp(progress * 2.0 - 1.0, 0.0, 1.0);
        p.drawLine(r.topLeft(), r.topLeft() + (r.bottomRight() - r.topLeft()) * a);
        if (b > 0.0) {
            p.drawLine(r.topRight(), r.topRight() + (r.bottomLeft() - r.topRight()) * b);
        }
    } else {
        const int span = static_cast<int>(-360.0 * 16.0 * progress);  // clockwise
        p.drawArc(r, 90 * 16, span);
    }
}

void BoardWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const auto win = board_.checkWinner();
    const auto onWinLine = [&](int r, int c) {
        return win && std::any_of(win->line.begin(), win->line.end(), [&](const ttt::Move& m) {
                   return m.row == r && m.col == c;
               });
    };

    // Tiles.
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const QRectF cell = cellRect(r, c);
            QColor fill = theme::kTile;
            if (onWinLine(r, c) && winProgress_ > 0.0) {
                fill = theme::kTileWin;
            } else if (interactive_ && hover_ && hover_->row == r && hover_->col == c &&
                       board_.isEmpty(r, c)) {
                fill = theme::kTileHover;
            }
            p.setPen(Qt::NoPen);
            p.setBrush(fill);
            p.drawRoundedRect(cell, kRadius, kRadius);
        }
    }

    // Marks (the newest one animates in).
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const ttt::Cell cellValue = board_.getCell(r, c);
            if (cellValue == ttt::Cell::Empty) {
                continue;
            }
            const bool isLast = lastMove_ && lastMove_->row == r && lastMove_->col == c;
            drawMark(p, cellRect(r, c), ttt::toSymbol(cellValue), isLast ? markProgress_ : 1.0,
                     1.0);
        }
    }

    // Ghost preview of the next mark under the mouse.
    if (interactive_ && hover_ && board_.isValidMove(*hover_)) {
        drawMark(p, cellRect(hover_->row, hover_->col), toMove_, 1.0, 0.18);
    }

    // Winning line.
    if (win && winProgress_ > 0.0) {
        const QPointF from = cellRect(win->line[0].row, win->line[0].col).center();
        const QPointF to = cellRect(win->line[2].row, win->line[2].col).center();
        const QPointF dir = (to - from) * 0.16;  // extend slightly past the end cells
        const QPointF a = from - dir;
        const QPointF b = to + dir;
        QColor color = theme::kWinLine;
        color.setAlphaF(0.85f);
        p.setPen(QPen(color, std::max<qreal>(8.0, cellRect(0, 0).width() * 0.08), Qt::SolidLine,
                      Qt::RoundCap));
        p.drawLine(a, a + (b - a) * winProgress_);
    }
}

void BoardWidget::mouseMoveEvent(QMouseEvent* event) {
    const auto cell = cellAt(event->position());
    if (cell != hover_) {
        hover_ = cell;
        update();
    }
}

void BoardWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || !interactive_) {
        return;
    }
    if (const auto cell = cellAt(event->position())) {
        emit cellClicked(cell->row, cell->col);
    }
}

void BoardWidget::leaveEvent(QEvent*) {
    hover_.reset();
    update();
}
