#include "gamescenerenderer.h"

#include "buttongroup.h"
#include "cardpanel.h"
#include "gamesession.h"
#include "gamecontroll.h"
#include "player.h"
#include "turntimercontroller.h"
#include "tablelayout.h"

#include <QFont>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QtAlgorithms>

namespace {

constexpr int SettlementYOffset = -50;

} // namespace

GameSceneRenderer::GameSceneRenderer(const GameSceneWidgets &widgets, GameControll *game)
    : widgets(widgets)
    , game(game)
    , cardBack()
    , leftScoreLabel(nullptr)
    , rightScoreLabel(nullptr)
    , userScoreLabel(nullptr)
    , clockLabel(nullptr)
    , gameContinueButton(nullptr)
    , userSelectionEnabled(false)
{
    cardSheet.load(":/images/card.png");
    cardBack = cardSheet.copy(TableLayout::CardWidth * 2,
                              TableLayout::CardHeight * 4,
                              TableLayout::CardWidth,
                              TableLayout::CardHeight);
    clockPixmap.load(":/images/clock.png");

    auto initScoreLabel = [this]() {
        QLabel *label = new QLabel(this->widgets.centralWidget);
        label->setFixedSize(70, 24);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("color: white; background: transparent; font-size: 16px; font-weight: bold;");
        label->hide();
        return label;
    };
    leftScoreLabel = initScoreLabel();
    rightScoreLabel = initScoreLabel();
    userScoreLabel = initScoreLabel();

    clockLabel = new QLabel(widgets.centralWidget);
    clockLabel->setPixmap(clockPixmap);
    clockLabel->setFixedSize(70, 70);
    clockLabel->hide();

    gameContinueButton = new QPushButton(QStringLiteral("继续游戏"), widgets.centralWidget);
    gameContinueButton->setFixedSize(231, 48);
    gameContinueButton->setStyleSheet(
        "QPushButton { color: white; border: none; font-size: 20px; font-weight: bold; "
        "border-image: url(:/images/button_normal.png); }"
        "QPushButton:hover { border-image: url(:/images/button_hover.png); }"
        "QPushButton:pressed { border-image: url(:/images/button_pressed.png); }");
    gameContinueButton->hide();
}

GameSceneRenderer::~GameSceneRenderer()
{
    clearDynamicWidgets();
}

void GameSceneRenderer::render(const GameSession &session, const TurnTimerController &turnTimer)
{
    clearDynamicWidgets();
    userSelectionEnabled = false;
    positionButtonGroup(session.gameActive());

    renderBottomCards(session);
    renderRobotHand(game->getRobotLeft(), TableLayout::leftRobotHandOrigin());
    renderRobotHand(game->getRobotRight(), TableLayout::rightRobotHandOrigin(tableWidth()));
    renderPendingCards(session);
    renderBidActions(session);
    renderUserHand(session);

    if (session.isHudVisible()) {
        updateScores();
        updateAvatars(session);
    } else {
        setHudVisible(false);
    }

    updateContinueButton(session);
    updateTurnTimerView(session, turnTimer);
    raiseSceneWidgets(session);
}

Cards GameSceneRenderer::selectedCards() const
{
    Cards cards;
    for (const Card &card : selectedUserCards) {
        cards.add(card);
    }
    return cards;
}

QPushButton *GameSceneRenderer::continueButton() const
{
    return gameContinueButton;
}

void GameSceneRenderer::clearDynamicWidgets()
{
    qDeleteAll(cardWidgets);
    cardWidgets.clear();
    qDeleteAll(actionLabels);
    actionLabels.clear();
}

void GameSceneRenderer::setHudVisible(bool visible)
{
    widgets.leftAvatarLabel->setVisible(visible);
    widgets.rightAvatarLabel->setVisible(visible);
    widgets.userAvatarLabel->setVisible(visible);
    leftScoreLabel->setVisible(visible);
    rightScoreLabel->setVisible(visible);
    userScoreLabel->setVisible(visible);
}

void GameSceneRenderer::positionButtonGroup(bool gameActive)
{
    int x = (tableWidth() - widgets.buttonGroup->width()) / 2;
    int y = TableLayout::buttonGroupY(gameActive, tableHeight(), widgets.buttonGroup->height());
    widgets.buttonGroup->move(x, y);
}

void GameSceneRenderer::renderBottomCards(const GameSession &session)
{
    if (session.showingGameResult()) {
        renderGameResult(session);
        return;
    }

    QVector<Card> cards = session.bottomCards().SortCard(Cards::Asc);
    QPoint origin = TableLayout::bottomCardsOrigin(tableWidth());
    bool showFront = session.currentPlayer() != nullptr;
    for (int i = 0; i < cards.size(); ++i) {
        CardPanel *panel = createCardPanel(cards[i], nullptr, showFront);
        panel->move(origin.x() + i * (TableLayout::CardWidth + 16), origin.y());
    }
}

void GameSceneRenderer::renderGameResult(const GameSession &session)
{
    QPixmap pixmap(session.gameResultImage());
    if (!pixmap.isNull()) {
        QLabel *label = new QLabel(widgets.centralWidget);
        label->setPixmap(pixmap);
        label->setFixedSize(pixmap.size());
        int totalWidth = TableLayout::bottomCardsTotalWidth();
        int x = (tableWidth() - totalWidth) / 2 + (totalWidth - label->width()) / 2;
        label->move(x, 48);
        label->show();
        label->raise();
        actionLabels << label;
    }

    renderScoreChanges(session);
}

void GameSceneRenderer::renderScoreChanges(const GameSession &session)
{
    auto formatDelta = [](int delta) {
        return QString("%1%2分").arg(delta >= 0 ? "+" : "").arg(delta);
    };

    QPixmap panelPixmap = QPixmap(":/images/gameover.png")
                              .scaled(320, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QLabel *panel = new QLabel(widgets.centralWidget);
    panel->setPixmap(panelPixmap);
    panel->setFixedSize(panelPixmap.size());
    panel->move((tableWidth() - panel->width()) / 2,
                (tableHeight() - panel->height()) / 2 + 42 + SettlementYOffset);
    panel->show();
    panel->raise();
    actionLabels << panel;

    QLabel *label = new QLabel(panel);
    label->setFixedSize(panel->width() - 64, 128);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("color: white; background: transparent; font-size: 20px; font-weight: bold;");
    label->setText(QStringLiteral("玩家 %1\n左机器人 %2\n右机器人 %3")
                       .arg(formatDelta(session.scoreDeltaFor(game->getUserPlayer())),
                            formatDelta(session.scoreDeltaFor(game->getRobotLeft())),
                            formatDelta(session.scoreDeltaFor(game->getRobotRight()))));
    label->move(32, 155);
    label->show();
}

void GameSceneRenderer::renderRobotHand(Player *player, const QPoint &pos)
{
    QVector<Card> cards = player->getCards().SortCard(Cards::Asc);
    int count = cards.size();
    int spacing = 0;
    if (count > 1) {
        int availableHeight = tableHeight() - pos.y() - 120;
        spacing = (availableHeight - TableLayout::CardHeight) / (count - 1);
        spacing = qBound(8, spacing, 18);
    }
    for (int i = 0; i < count; ++i) {
        CardPanel *panel = createCardPanel(cards[i], player, false);
        panel->move(pos.x(), pos.y() + i * spacing);
    }
}

void GameSceneRenderer::renderUserHand(const GameSession &session)
{
    QVector<Card> cards = game->getUserPlayer()->getCards().SortCard(Cards::Desc);
    if (cards.isEmpty()) {
        userSelectionEnabled = false;
        selectedUserCards.clear();
        return;
    }

    userSelectionEnabled = session.gameActive()
        && !session.biddingActive()
        && !session.waitingForNextRound()
        && !session.showingGameResult()
        && session.currentPlayer() == game->getUserPlayer();

    if (!userSelectionEnabled) {
        selectedUserCards.clear();
    } else {
        QSet<Card> currentHandCards;
        for (const Card &card : cards) {
            currentHandCards.insert(card);
        }
        selectedUserCards.intersect(currentHandCards);
    }

    int spacing = TableLayout::userHandSpacing(tableWidth(), cards.size());
    int x = TableLayout::userHandX(tableWidth(), widgets.userAvatarLabel->width(), cards.size());
    int y = TableLayout::userCardsY(tableHeight());

    QVector<CardPanel *> userPanels;
    for (int i = 0; i < cards.size(); ++i) {
        CardPanel *panel = createCardPanel(cards[i], game->getUserPlayer(), true);
        panel->setProperty("baseY", y);
        bool selected = selectedUserCards.contains(cards[i]);
        panel->setIsSelect(selected);
        panel->move(x + i * spacing, selected ? y - TableLayout::SelectOffset : y);
        userPanels << panel;
    }

    for (CardPanel *panel : userPanels) {
        panel->raise();
    }
}

void GameSceneRenderer::renderPendingCards(const GameSession &session)
{
    renderPlayerAction(session, game->getRobotLeft());
    renderPlayerAction(session, game->getRobotRight());
    renderPlayerAction(session, game->getUserPlayer());
}

void GameSceneRenderer::renderPlayerAction(const GameSession &session, Player *player)
{
    Cards playedCards = session.playedCardsFor(player);
    if (playedCards.isEmpty()) {
        if (session.hasPassed(player)) {
            renderPassAction(session, player);
        }
        return;
    }

    QVector<Card> cards = playedCards.SortCard(Cards::Desc);
    int spacing = cards.size() > 1 ? 34 : 0;
    int totalWidth = TableLayout::CardWidth + spacing * (cards.size() - 1);
    QPoint pos = TableLayout::actionPosition(seatOf(session, player), tableWidth(), tableHeight(), totalWidth);

    for (int i = 0; i < cards.size(); ++i) {
        CardPanel *panel = createCardPanel(cards[i], nullptr, true);
        panel->move(pos.x() + i * spacing, pos.y());
        panel->raise();
    }
}

void GameSceneRenderer::renderPassAction(const GameSession &session, Player *player)
{
    QPixmap passPixmap(":/images/pass.png");
    QLabel *label = new QLabel(widgets.centralWidget);
    label->setPixmap(passPixmap);
    label->setFixedSize(passPixmap.size());
    QPoint pos = TableLayout::actionPosition(seatOf(session, player), tableWidth(), tableHeight(), label->width());
    label->move(pos);
    label->show();
    label->raise();
    actionLabels << label;
}

void GameSceneRenderer::renderBidActions(const GameSession &session)
{
    if (!session.biddingActive() && !session.waitingForGameStart()) {
        return;
    }

    renderBidAction(session, game->getRobotLeft(), session.bidActionFor(game->getRobotLeft()));
    renderBidAction(session, game->getRobotRight(), session.bidActionFor(game->getRobotRight()));
    renderBidAction(session, game->getUserPlayer(), session.bidActionFor(game->getUserPlayer()));
    renderBidScore(session);
}

void GameSceneRenderer::renderBidAction(const GameSession &session,
                                        Player *player,
                                        SeatState::BidAction action)
{
    QString imagePath;
    switch (action) {
    case SeatState::CallLord:
        imagePath = ":/images/jiaodizhu.png";
        break;
    case SeatState::RobLord:
        imagePath = ":/images/qiangdizhu.png";
        break;
    case SeatState::NoRob:
        imagePath = ":/images/buqinag.png";
        break;
    case SeatState::None:
        return;
    }

    QPixmap pixmap(imagePath);
    QLabel *label = new QLabel(widgets.centralWidget);
    label->setPixmap(pixmap);
    label->setFixedSize(pixmap.size());
    label->move(TableLayout::bidActionPosition(seatOf(session, player), tableWidth(), tableHeight(), label->size()));
    label->show();
    label->raise();
    actionLabels << label;
}

void GameSceneRenderer::renderBidScore(const GameSession &session)
{
    if (session.displayedBidScore() <= 0) {
        return;
    }

    QString imagePath = QString(":/images/score%1.png").arg(session.displayedBidScore());
    QPixmap pixmap(imagePath);
    QLabel *label = new QLabel(widgets.centralWidget);
    label->setPixmap(pixmap);
    label->setFixedSize(pixmap.size());
    int bottomCardsBottom = 48 + TableLayout::CardHeight;
    int clockTop = (tableHeight() - 70) / 2;
    int y = bottomCardsBottom + (clockTop - bottomCardsBottom - label->height()) / 2;
    label->move((tableWidth() - label->width()) / 2, y);
    label->show();
    label->raise();
    actionLabels << label;
}

void GameSceneRenderer::updateScores()
{
    userScoreLabel->setText(QString("%1分").arg(game->getUserPlayer()->getScore()));
    leftScoreLabel->setText(QString("%1分").arg(game->getRobotLeft()->getScore()));
    rightScoreLabel->setText(QString("%1分").arg(game->getRobotRight()->getScore()));
}

void GameSceneRenderer::updateAvatars(const GameSession &session)
{
    const QSize normalAvatarSize(84, 120);
    const QSize rightLordAvatarSize(84, 120);
    QPoint leftCardsPos = TableLayout::leftRobotHandOrigin();
    QPoint rightCardsPos = TableLayout::rightRobotHandOrigin(tableWidth());

    widgets.leftAvatarLabel->setFixedSize(normalAvatarSize);
    setAvatarImage(widgets.leftAvatarLabel,
                   game->getRobotLeft(),
                   ":/images/farmer_man_1.png",
                   ":/images/farmer_woman_1.png");
    widgets.leftAvatarLabel->move(leftCardsPos.x() - widgets.leftAvatarLabel->width() - 8, TableLayout::RobotAvatarY);
    leftScoreLabel->move(widgets.leftAvatarLabel->x() + (widgets.leftAvatarLabel->width() - leftScoreLabel->width()) / 2,
                         widgets.leftAvatarLabel->y() + widgets.leftAvatarLabel->height() + 4);

    if (game->getRobotRight()->getRole() == Player::Lord) {
        widgets.rightAvatarLabel->setFixedSize(rightLordAvatarSize);
        QPixmap rightLordPixmap(":/images/lord_man_3.png");
        widgets.rightAvatarLabel->setPixmap(rightLordPixmap.copy(138, 183, 855, 1052)
                                                .scaled(widgets.rightAvatarLabel->size(),
                                                        Qt::IgnoreAspectRatio,
                                                        Qt::SmoothTransformation));
    } else {
        widgets.rightAvatarLabel->setFixedSize(normalAvatarSize);
        setAvatarImage(widgets.rightAvatarLabel,
                       game->getRobotRight(),
                       ":/images/farmer-right.png",
                       ":/images/farmer-right.png");
    }
    int rightAvatarY = TableLayout::RobotAvatarY + normalAvatarSize.height() - widgets.rightAvatarLabel->height();
    if (game->getRobotRight()->getRole() == Player::Lord) {
        rightAvatarY += 4;
    }
    widgets.rightAvatarLabel->move(rightCardsPos.x() + TableLayout::CardWidth + 8, rightAvatarY);
    rightScoreLabel->move(widgets.rightAvatarLabel->x() + (widgets.rightAvatarLabel->width() - rightScoreLabel->width()) / 2,
                          widgets.rightAvatarLabel->y() + widgets.rightAvatarLabel->height() + 4);

    QVector<Card> userCards = game->getUserPlayer()->getCards().SortCard(Cards::Desc);
    int userCardsX = userCards.isEmpty()
        ? tableWidth() / 2
        : TableLayout::userHandX(tableWidth(), widgets.userAvatarLabel->width(), userCards.size());
    int userCardsY = TableLayout::userCardsY(tableHeight());

    setAvatarImage(widgets.userAvatarLabel,
                   game->getUserPlayer(),
                   ":/images/farmer_man_2.png",
                   ":/images/farmer_woman_2.png");
    widgets.userAvatarLabel->move(qMax(8, userCardsX - widgets.userAvatarLabel->width() - 10), userCardsY);
    userScoreLabel->move(widgets.userAvatarLabel->x() + (widgets.userAvatarLabel->width() - userScoreLabel->width()) / 2,
                         widgets.userAvatarLabel->y() - userScoreLabel->height() - 4);

    setHudVisible(true);
}

void GameSceneRenderer::updateContinueButton(const GameSession &session)
{
    if (!session.showingGameResult()) {
        gameContinueButton->hide();
        return;
    }

    QPixmap panelPixmap = QPixmap(":/images/gameover.png")
                              .scaled(320, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    int panelX = (tableWidth() - panelPixmap.width()) / 2;
    int panelY = (tableHeight() - panelPixmap.height()) / 2 + 42 + SettlementYOffset;
    gameContinueButton->move(panelX + (panelPixmap.width() - gameContinueButton->width()) / 2,
                             panelY + panelPixmap.height() - gameContinueButton->height() - 14);
    gameContinueButton->show();
}

void GameSceneRenderer::updateTurnTimerView(const GameSession &session, const TurnTimerController &turnTimer)
{
    if (!turnTimer.isActive() || turnTimer.player() == nullptr || session.showingGameResult()) {
        clockLabel->hide();
        return;
    }

    QPixmap pixmap = clockPixmap;
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::black);
    QFont font = painter.font();
    font.setPointSize(18);
    font.setBold(true);
    painter.setFont(font);
    QRect textRect = pixmap.rect().translated(0, 4);
    painter.drawText(textRect, Qt::AlignCenter, QString::number(turnTimer.secondsLeft()));
    painter.end();

    clockLabel->setPixmap(pixmap);
    clockLabel->move(TableLayout::timerPosition(tableWidth(), tableHeight()));
    clockLabel->show();
    clockLabel->raise();
}

void GameSceneRenderer::raiseSceneWidgets(const GameSession &session)
{
    for (QLabel *label : actionLabels) {
        label->raise();
    }

    widgets.leftAvatarLabel->raise();
    widgets.rightAvatarLabel->raise();
    widgets.userAvatarLabel->raise();
    leftScoreLabel->raise();
    rightScoreLabel->raise();
    userScoreLabel->raise();

    if (session.showingGameResult()) {
        for (QLabel *label : actionLabels) {
            label->raise();
        }
    }

    clockLabel->raise();
    gameContinueButton->raise();
    widgets.buttonGroup->raise();
}

CardPanel *GameSceneRenderer::createCardPanel(const Card &card, Player *owner, bool front)
{
    QPixmap frontPixmap = pixmapForCard(card);
    CardPanel *panel = new CardPanel(widgets.centralWidget);
    panel->SetCard(card);
    panel->setPlayer(owner);
    panel->setImage(frontPixmap, cardBack);
    panel->setIsFront(front);
    panel->show();
    cardWidgets << panel;

    QObject::connect(panel, &CardPanel::clicked, [this, panel]() {
        if (!userSelectionEnabled || panel->getPlayer() != game->getUserPlayer()) {
            return;
        }
        bool selected = !panel->getIsSelect();
        panel->setIsSelect(selected);
        if (selected) {
            selectedUserCards.insert(panel->GetCard());
        } else {
            selectedUserCards.remove(panel->GetCard());
        }
        int baseY = panel->property("baseY").toInt();
        panel->move(panel->x(), selected ? baseY - TableLayout::SelectOffset : baseY);
    });
    return panel;
}

QPixmap GameSceneRenderer::pixmapForCard(const Card &card) const
{
    int row = 0;
    int col = 0;
    if (card.getPoint() == Card::Card_SJ) {
        row = 4;
        col = 0;
    } else if (card.getPoint() == Card::Card_BJ) {
        row = 4;
        col = 1;
    } else {
        row = static_cast<int>(card.getSuit()) - 1;
        col = static_cast<int>(card.getPoint()) - static_cast<int>(Card::Card_3);
    }
    return cardSheet.copy(col * TableLayout::CardWidth,
                          row * TableLayout::CardHeight,
                          TableLayout::CardWidth,
                          TableLayout::CardHeight);
}

void GameSceneRenderer::setAvatarImage(QLabel *label, Player *player, const QString &farmerMan, const QString &farmerWoman)
{
    QString imagePath = ":/images/lord_man_1.png";
    if (player->getRole() != Player::Lord) {
        imagePath = player->getSex() == Player::Woman ? farmerWoman : farmerMan;
    }
    label->setPixmap(QPixmap(imagePath));
}

SeatState::PlayerSeat GameSceneRenderer::seatOf(const GameSession &session, Player *player) const
{
    return session.seatOf(player);
}

int GameSceneRenderer::tableWidth() const
{
    QWidget *window = widgets.centralWidget->window();
    return window ? window->width() : widgets.centralWidget->width();
}

int GameSceneRenderer::tableHeight() const
{
    QWidget *window = widgets.centralWidget->window();
    return window ? window->height() : widgets.centralWidget->height();
}
