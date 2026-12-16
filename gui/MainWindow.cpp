#include "MainWindow.hpp"

#include <QButtonGroup>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

#include "BoardWidget.hpp"
#include "Theme.hpp"

using namespace ttt;

namespace {

constexpr int kComputerDelayMs = 420;

QString qs(const std::string& s) { return QString::fromStdString(s); }
QString symbolText(Symbol s) { return QString(QChar(toChar(s))); }

QPushButton* makeSegment(const QString& text, QButtonGroup* group, int id) {
    auto* button = new QPushButton(text);
    button->setObjectName("segment");
    button->setCheckable(true);
    button->setCursor(Qt::PointingHandCursor);
    group->addButton(button, id);
    return button;
}

QFrame* makeChip(QLabel*& name, QLabel*& value, const QString& title) {
    auto* chip = new QFrame;
    chip->setObjectName("chip");
    auto* layout = new QVBoxLayout(chip);
    layout->setContentsMargins(10, 8, 10, 8);
    layout->setSpacing(0);
    value = new QLabel("0");
    value->setObjectName("chipValue");
    value->setAlignment(Qt::AlignCenter);
    name = new QLabel(title);
    name->setObjectName("chipName");
    name->setAlignment(Qt::AlignCenter);
    layout->addWidget(value);
    layout->addWidget(name);
    return chip;
}

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    setObjectName("root");
    setWindowTitle("Tic-Tac-Toe");
    setStyleSheet(theme::styleSheet());

    aiTimer_.setSingleShot(true);
    connect(&aiTimer_, &QTimer::timeout, this, &MainWindow::playComputerMove);

    buildUi();
    refresh();
    scheduleComputerIfNeeded();
}

void MainWindow::buildUi() {
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(18, 18, 18, 18);

    auto* card = new QFrame;
    card->setObjectName("card");
    auto* shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(28);
    shadow->setOffset(0, 6);
    shadow->setColor(QColor(15, 23, 42, 40));
    card->setGraphicsEffect(shadow);
    outer->addWidget(card);

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 20, 24, 22);
    layout->setSpacing(14);

    // ---- Header ------------------------------------------------------------
    auto* title = new QLabel("Tic-Tac-Toe");
    title->setObjectName("title");
    auto* subtitle = new QLabel("Modern C++20  ·  Qt 6  ·  Minimax AI");
    subtitle->setObjectName("subtitle");
    auto* header = new QVBoxLayout;
    header->setSpacing(2);
    header->addWidget(title);
    header->addWidget(subtitle);
    layout->addLayout(header);

    // ---- Settings ----------------------------------------------------------
    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(10);
    auto fieldLabel = [](const QString& text) {
        auto* l = new QLabel(text);
        l->setObjectName("fieldLabel");
        return l;
    };

    pvcRadio_ = new QRadioButton("Player vs Computer");
    pvpRadio_ = new QRadioButton("Player vs Player");
    pvcRadio_->setChecked(true);
    auto* modeRow = new QHBoxLayout;
    modeRow->setSpacing(16);
    modeRow->addWidget(pvcRadio_);
    modeRow->addWidget(pvpRadio_);
    modeRow->addStretch();
    grid->addWidget(fieldLabel("Game mode"), 0, 0);
    grid->addLayout(modeRow, 0, 1);

    difficultyGroup_ = new QButtonGroup(this);
    auto* diffRow = new QHBoxLayout;
    diffRow->setSpacing(6);
    diffRow->addWidget(makeSegment("Easy", difficultyGroup_, static_cast<int>(Difficulty::Easy)));
    diffRow->addWidget(makeSegment("Medium", difficultyGroup_, static_cast<int>(Difficulty::Medium)));
    diffRow->addWidget(makeSegment("Hard", difficultyGroup_, static_cast<int>(Difficulty::Hard)));
    diffRow->addStretch();
    difficultyGroup_->button(static_cast<int>(session_.config().difficulty))->setChecked(true);
    difficultyLabel_ = fieldLabel("Difficulty");
    grid->addWidget(difficultyLabel_, 1, 0);
    grid->addLayout(diffRow, 1, 1);

    sideGroup_ = new QButtonGroup(this);
    auto* sideRow = new QHBoxLayout;
    sideRow->setSpacing(6);
    sideRow->addWidget(makeSegment("X", sideGroup_, 0));
    sideRow->addWidget(makeSegment("O", sideGroup_, 1));
    sideRow->addStretch();
    sideGroup_->button(0)->setChecked(true);
    sideLabel_ = fieldLabel("You play");
    grid->addWidget(sideLabel_, 2, 0);
    grid->addLayout(sideRow, 2, 1);

    firstGroup_ = new QButtonGroup(this);
    firstP1_ = makeSegment("You", firstGroup_, 0);
    firstP2_ = makeSegment("Computer", firstGroup_, 1);
    firstP1_->setChecked(true);
    auto* firstRow = new QHBoxLayout;
    firstRow->setSpacing(6);
    firstRow->addWidget(firstP1_);
    firstRow->addWidget(firstP2_);
    firstRow->addStretch();
    grid->addWidget(fieldLabel("First move"), 3, 0);
    grid->addLayout(firstRow, 3, 1);
    grid->setColumnStretch(1, 1);
    layout->addLayout(grid);

    // ---- Board + status ----------------------------------------------------
    board_ = new BoardWidget;
    layout->addWidget(board_, 1);

    status_ = new QLabel;
    status_->setObjectName("status");
    status_->setAlignment(Qt::AlignCenter);
    layout->addWidget(status_);

    // ---- Scores ------------------------------------------------------------
    QLabel* drawsName = nullptr;
    auto* scores = new QHBoxLayout;
    scores->setSpacing(10);
    scores->addWidget(makeChip(score1Name_, score1Value_, "You"));
    scores->addWidget(makeChip(drawsName, drawsValue_, "Draws"));
    scores->addWidget(makeChip(score2Name_, score2Value_, "Computer"));
    layout->addLayout(scores);

    // ---- Buttons -----------------------------------------------------------
    auto* newRound = new QPushButton("New Round");
    newRound->setObjectName("primary");
    newRound->setCursor(Qt::PointingHandCursor);
    newRound->setToolTip("Clear the board and keep the scores (N)");
    auto* resetScore = new QPushButton("Reset Score");
    resetScore->setObjectName("secondary");
    resetScore->setCursor(Qt::PointingHandCursor);
    resetScore->setToolTip("Set all scores to zero and clear the board");
    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(10);
    buttons->addWidget(newRound);
    buttons->addWidget(resetScore);
    layout->addLayout(buttons);

    // ---- Wiring ------------------------------------------------------------
    connect(board_, &BoardWidget::cellClicked, this, &MainWindow::onCellClicked);
    connect(pvcRadio_, &QRadioButton::toggled, this, [this](bool on) {
        if (on) onModeChanged();
    });
    connect(pvpRadio_, &QRadioButton::toggled, this, [this](bool on) {
        if (on) onModeChanged();
    });
    connect(difficultyGroup_, &QButtonGroup::idClicked, this, &MainWindow::onDifficultyChanged);
    connect(sideGroup_, &QButtonGroup::idClicked, this, &MainWindow::onSidesChanged);
    connect(firstGroup_, &QButtonGroup::idClicked, this, &MainWindow::onSidesChanged);
    connect(newRound, &QPushButton::clicked, this, &MainWindow::onNewRound);
    connect(resetScore, &QPushButton::clicked, this, &MainWindow::onResetScore);

    setMinimumSize(420, 720);
    resize(460, 780);
}

// ============================================================================
// Event handlers
// ============================================================================

bool MainWindow::humanCanMove() const { return !session_.isOver() && !session_.isComputerTurn(); }

void MainWindow::onCellClicked(int row, int col) {
    if (!humanCanMove()) {
        return;
    }
    if (session_.playHumanMove({row, col}) == PlaceResult::Ok) {
        refresh();
        scheduleComputerIfNeeded();
    }
}

void MainWindow::onModeChanged() {
    aiTimer_.stop();
    GameConfig cfg = session_.config();
    cfg.mode = pvcRadio_->isChecked() ? GameMode::PlayerVsComputer : GameMode::PlayerVsPlayer;
    session_.configure(cfg);  // a different matchup starts a fresh scoreboard
    refresh();
    scheduleComputerIfNeeded();
}

void MainWindow::onDifficultyChanged(int id) {
    session_.changeDifficulty(static_cast<Difficulty>(id));  // ComputerPlayer::setStrategy
    refresh();
}

void MainWindow::onSidesChanged() {
    aiTimer_.stop();
    session_.setSides(sideGroup_->checkedId() == 0 ? Symbol::X : Symbol::O,
                      firstGroup_->checkedId() == 0);
    refresh();
    scheduleComputerIfNeeded();
}

void MainWindow::onNewRound() {
    aiTimer_.stop();
    session_.newRound();
    refresh();
    scheduleComputerIfNeeded();
}

void MainWindow::onResetScore() {
    aiTimer_.stop();
    session_.resetScore();
    refresh();
    scheduleComputerIfNeeded();
}

void MainWindow::playComputerMove() {
    if (session_.playComputerMove()) {
        refresh();
    }
}

void MainWindow::scheduleComputerIfNeeded() {
    if (session_.isComputerTurn()) {
        aiTimer_.start(kComputerDelayMs);
    }
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    const int key = event->key();
    if (key >= Qt::Key_1 && key <= Qt::Key_9) {
        const int index = key - Qt::Key_1;
        onCellClicked(index / 3, index % 3);
        return;
    }
    if (key == Qt::Key_N) {
        onNewRound();
        return;
    }
    QWidget::keyPressEvent(event);
}

// ============================================================================
// Rendering from state
// ============================================================================

void MainWindow::refresh() {
    const bool pvc = session_.config().mode == GameMode::PlayerVsComputer;
    const Symbol p1 = session_.player1Symbol();
    const Symbol p2 = session_.player2Symbol();

    // Settings labels depend on the mode.
    for (QAbstractButton* b : difficultyGroup_->buttons()) {
        b->setEnabled(pvc);
    }
    difficultyLabel_->setEnabled(pvc);
    sideLabel_->setText(pvc ? "You play" : "Player 1 plays");
    firstP1_->setText(pvc ? "You" : "Player 1");
    firstP2_->setText(pvc ? "Computer" : "Player 2");

    board_->setState(session_.board(), session_.lastMove(), humanCanMove(), session_.currentTurn());

    // Status line.
    QString text;
    QColor color("#1F2937");
    switch (session_.status()) {
        case GameStatus::InProgress: {
            const Symbol turn = session_.currentTurn();
            if (session_.isComputerTurn()) {
                text = QString("Computer is thinking…");
                color = QColor("#6B7280");
            } else if (pvc) {
                text = QString("Your turn (%1)").arg(symbolText(turn));
                color = theme::colorFor(turn);
            } else {
                text = QString("%1's turn (%2)").arg(qs(session_.labelFor(turn)), symbolText(turn));
                color = theme::colorFor(turn);
            }
            break;
        }
        case GameStatus::Draw:
            text = "It's a draw!";
            color = QColor("#D97706");
            break;
        case GameStatus::XWins:
        case GameStatus::OWins: {
            const Symbol winner = session_.status() == GameStatus::XWins ? Symbol::X : Symbol::O;
            if (pvc) {
                const bool humanWon = winner == p1;
                text = humanWon ? "You win!" : "Computer wins!";
                color = humanWon ? theme::kWinLine : theme::kO;
            } else {
                text = QString("%1 wins! (%2)").arg(qs(session_.labelFor(winner)), symbolText(winner));
                color = theme::kWinLine;
            }
            break;
        }
    }
    status_->setText(text);
    status_->setStyleSheet(QString("color: %1;").arg(color.name()));

    // Score chips, coloured by each side's symbol.
    const Scoreboard& s = session_.scores();
    score1Name_->setText(QString("%1 (%2)").arg(qs(session_.label1()), symbolText(p1)));
    score2Name_->setText(QString("%1 (%2)").arg(qs(session_.label2()), symbolText(p2)));
    score1Value_->setText(QString::number(s.player1Wins));
    score2Value_->setText(QString::number(s.player2Wins));
    drawsValue_->setText(QString::number(s.draws));
    score1Value_->setStyleSheet(QString("color: %1;").arg(theme::colorFor(p1).name()));
    score2Value_->setStyleSheet(QString("color: %1;").arg(theme::colorFor(p2).name()));
    drawsValue_->setStyleSheet("color: #6B7280;");
}
