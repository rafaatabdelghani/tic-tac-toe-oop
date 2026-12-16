#pragma once
// BoardWidget: custom-painted, animated 3x3 board. Pure view: it owns no game
// rules and only reports clicks through the cellClicked signal.

#include <QVariantAnimation>
#include <QWidget>
#include <optional>

#include "Board.hpp"

class BoardWidget final : public QWidget {
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);

    /// Pushes a new state to draw. `interactive` enables hover/click feedback and
    /// `toMove` decides which "ghost" mark is previewed under the mouse.
    void setState(const ttt::Board& board, std::optional<ttt::Move> lastMove, bool interactive,
                  ttt::Symbol toMove);

    [[nodiscard]] QSize sizeHint() const override { return {360, 360}; }
    [[nodiscard]] QSize minimumSizeHint() const override { return {240, 240}; }
    [[nodiscard]] bool hasHeightForWidth() const override { return true; }
    [[nodiscard]] int heightForWidth(int w) const override { return w; }

signals:
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    [[nodiscard]] QRectF boardRect() const;
    [[nodiscard]] QRectF cellRect(int row, int col) const;
    [[nodiscard]] std::optional<ttt::Move> cellAt(const QPointF& pos) const;
    void drawMark(QPainter& p, const QRectF& cell, ttt::Symbol symbol, qreal progress,
                  qreal opacity) const;

    ttt::Board board_;
    std::optional<ttt::Move> lastMove_;
    std::optional<ttt::Move> hover_;
    bool interactive_{true};
    ttt::Symbol toMove_{ttt::Symbol::X};

    QVariantAnimation markAnim_;  // draws the newest mark stroke by stroke
    QVariantAnimation winAnim_;   // sweeps the winning line across the board
    qreal markProgress_{1.0};
    qreal winProgress_{1.0};
};
