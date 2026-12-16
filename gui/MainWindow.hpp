#pragma once
// MainWindow: the Qt front-end. It translates widget events into GameSession
// calls and redraws from the session's state. All game rules live in the core.

#include <QTimer>
#include <QWidget>

#include "GameSession.hpp"

class BoardWidget;
class QButtonGroup;
class QLabel;
class QPushButton;
class QRadioButton;

class MainWindow final : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent* event) override;  // 1-9 play a cell, N = new round

private slots:
    void onCellClicked(int row, int col);
    void onModeChanged();
    void onDifficultyChanged(int id);
    void onSidesChanged();
    void onNewRound();
    void onResetScore();
    void playComputerMove();

private:
    void buildUi();
    void refresh();
    void scheduleComputerIfNeeded();
    [[nodiscard]] bool humanCanMove() const;

    ttt::GameSession session_;
    QTimer aiTimer_;  // short "thinking" pause before the AI moves

    BoardWidget* board_{nullptr};
    QRadioButton* pvcRadio_{nullptr};
    QRadioButton* pvpRadio_{nullptr};
    QButtonGroup* difficultyGroup_{nullptr};  // Easy / Medium / Hard
    QLabel* difficultyLabel_{nullptr};
    QLabel* sideLabel_{nullptr};
    QButtonGroup* sideGroup_{nullptr};   // X / O for player 1
    QButtonGroup* firstGroup_{nullptr};  // who moves first
    QPushButton* firstP1_{nullptr};
    QPushButton* firstP2_{nullptr};
    QLabel* status_{nullptr};
    QLabel* score1Name_{nullptr};
    QLabel* score1Value_{nullptr};
    QLabel* drawsValue_{nullptr};
    QLabel* score2Name_{nullptr};
    QLabel* score2Value_{nullptr};
};
