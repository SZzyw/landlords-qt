#include "gamescenerenderer.h"

#include "buttongroup.h"
#include "cardpanel.h"
#include "gamecontroll.h"
#include "gamesession.h"
#include "player.h"
#include "tablelayout.h"
#include "turntimercontroller.h"

#include <QDateTime>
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

    gameContinueButton = new QPushButton(QStringLiteral("\u7ee7\u7eed\u6e38\u620f"), widgets.centralWidget);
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
    renderSpecialAnimation(session);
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
        int totalWidth = TableLayout::bottomCardsTotalWidth();
        int x = (tableWidth() - totalWidth) / 2 + (totalWidth - pixmap.width()) / 2;
        createActionPixmapLabel(pixmap, QPoint(x, 48));
    }

    renderScoreChanges(session);
}

void GameSceneRenderer::renderScoreChanges(const GameSession &session)
{
    auto formatDelta = [](int delta) {
        return QString("%1%2\u5206").arg(delta >= 0 ? "+" : "").arg(delta);
    };

    QPixmap panelPixmap = QPixmap(":/images/gameover.png")
                              .scaled(320, 400, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QLabel *panel = createActionPixmapLabel(
        panelPixmap,
        QPoint((tableWidth() - panelPixmap.width()) / 2,
               (tableHeight() - panelPixmap.height()) / 2 + 42 + SettlementYOffset));
    if (!panel) {
        return;
    }

    const auto players = game->players();
    QLabel *label = new QLabel(panel);
    label->setFixedSize(panel->width() - 64, 128);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("color: white; background: transparent; font-size: 20px; font-weight: bold;");
    label->setText(QStringLiteral("\u73a9\u5bb6 %1\n\u5de6\u673a\u5668\u4eba %2\n\u53f3\u673a\u5668\u4eba %3")
                       .arg(formatDelta(session.scoreDeltaFor(players[0])),
                            formatDelta(session.scoreDeltaFor(players[1])),
                            formatDelta(session.scoreDeltaFor(players[2]))));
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
    Player *userPlayer = game->getUserPlayer();
    QVector<Card> cards = userPlayer->getCards().SortCard(Cards::Desc);
    if (cards.isEmpty()) {
        userSelectionEnabled = false;
        selectedUserCards.clear();
        return;
    }

    userSelectionEnabled = session.gameActive()
        && !session.biddingActive()
        && !session.waitingForNextRound()
        && !session.specialAnimationActive()
        && !session.showingGameResult()
        && session.currentPlayer() == userPlayer;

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
        CardPanel *panel = createCardPanel(cards[i], userPlayer, true);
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
    for (Player *player : tablePlayers()) {
        renderPlayerAction(session, player);
    }
}

void GameSceneRenderer::renderSpecialAnimation(const GameSession &session)
{
    if (!session.specialAnimationActive()) {
        return;
    }

    const qint64 elapsedMs = qMax<qint64>(0, QDateTime::currentMSecsSinceEpoch() - session.specialAnimationStartMs());
    switch (session.specialAnimationType()) {
    case GameSession::BombAnimation:
        renderBombAnimation(elapsedMs, session.specialAnimationDurationMs());
        break;
    case GameSession::PlaneAnimation:
        renderPlaneAnimation(elapsedMs, session.specialAnimationDurationMs());
        break;
    case GameSession::NoSpecialAnimation:
        break;
    }
}

void GameSceneRenderer::renderBombAnimation(qint64 elapsedMs, int durationMs)
{
    const int frameCount = 12;
    const int safeDuration = qMax(1, durationMs);
    const int frameIndex = qBound(0, static_cast<int>(elapsedMs * frameCount / safeDuration), frameCount - 1);
    QPixmap pixmap(QString(":/images/bomb_%1.png").arg(frameIndex + 1));
    if (pixmap.isNull()) {
        return;
    }

    createActionPixmapLabel(
        pixmap,
        QPoint((tableWidth() - pixmap.width()) / 2, (tableHeight() - pixmap.height()) / 2 - 50));
}

void GameSceneRenderer::renderPlaneAnimation(qint64 elapsedMs, int durationMs)
{
    const int frameCount = 5;
    const int safeDuration = qMax(1, durationMs);
    const int frameIndex = qBound(0, static_cast<int>(elapsedMs * frameCount / safeDuration), frameCount - 1);
    QPixmap pixmap(QString(":/images/plane_%1.png").arg(frameIndex + 1));
    if (pixmap.isNull()) {
        return;
    }

    const qreal progress = qMin<qreal>(1.0, static_cast<qreal>(elapsedMs) / safeDuration);
    const int centerX = (tableWidth() - pixmap.width()) / 2;
    const int startX = centerX + 220;
    const int endX = centerX - 120;
    const int x = qRound(startX + (endX - startX) * progress);
    const qreal arc = qMax<qreal>(0.0, 1.0 - (2.0 * progress - 1.0) * (2.0 * progress - 1.0));
    const int baseY = (tableHeight() - pixmap.height()) / 2 - 70;
    const int y = baseY - qRound(36 * arc);

    createActionPixmapLabel(pixmap, QPoint(x, y));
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
    QPoint pos = TableLayout::actionPosition(seatOf(session, player), tableWidth(), tableHeight(), passPixmap.width());
    createActionPixmapLabel(passPixmap, pos);
}

void GameSceneRenderer::renderBidActions(const GameSession &session)
{
    if (!session.biddingActive() && !session.waitingForGameStart()) {
        return;
    }

    for (Player *player : tablePlayers()) {
        renderBidAction(session, player, session.bidActionFor(player));
    }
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
    createActionPixmapLabel(
        pixmap,
        TableLayout::bidActionPosition(seatOf(session, player), tableWidth(), tableHeight(), pixmap.size()));
}

void GameSceneRenderer::renderBidScore(const GameSession &session)
{
    if (session.displayedBidScore() <= 0) {
        return;
    }

    QString imagePath = QString(":/images/score%1.png").arg(session.displayedBidScore());
    QPixmap pixmap(imagePath);
    int bottomCardsBottom = 48 + TableLayout::CardHeight;
    int clockTop = (tableHeight() - 70) / 2;
    int y = bottomCardsBottom + (clockTop - bottomCardsBottom - pixmap.height()) / 2;
    createActionPixmapLabel(pixmap, QPoint((tableWidth() - pixmap.width()) / 2, y));
}

void GameSceneRenderer::updateScores()
{
    const auto players = game->players();
    QLabel *scoreLabels[] = {userScoreLabel, leftScoreLabel, rightScoreLabel};
    for (int i = 0; i < 3; ++i) {
        scoreLabels[i]->setText(QString("%1\u5206").arg(players[i]->getScore()));
    }
}

void GameSceneRenderer::updateAvatars(const GameSession &session)
{
    (void)session;

    const QSize normalAvatarSize(84, 120);
    const QSize rightLordAvatarSize(84, 120);
    const QPoint leftCardsPos = TableLayout::leftRobotHandOrigin();
    const QPoint rightCardsPos = TableLayout::rightRobotHandOrigin(tableWidth());
    Player *leftPlayer = game->getRobotLeft();
    Player *rightPlayer = game->getRobotRight();
    Player *userPlayer = game->getUserPlayer();

    layoutAvatar(widgets.leftAvatarLabel,
                 leftScoreLabel,
                 avatarPixmap(leftPlayer, ":/images/farmer_man_1.png", ":/images/farmer_woman_1.png"),
                 normalAvatarSize,
                 QPoint(leftCardsPos.x() - normalAvatarSize.width() - 8, TableLayout::RobotAvatarY),
                 false);

    const bool rightLord = rightPlayer->getRole() == Player::Lord;
    const QSize rightAvatarSize = rightLord ? rightLordAvatarSize : normalAvatarSize;
    int rightAvatarY = TableLayout::RobotAvatarY + normalAvatarSize.height() - rightAvatarSize.height();
    if (rightLord) {
        rightAvatarY += 4;
    }
    layoutAvatar(widgets.rightAvatarLabel,
                 rightScoreLabel,
                 rightLord
                     ? rightLordAvatarPixmap(rightAvatarSize)
                     : avatarPixmap(rightPlayer, ":/images/farmer-right.png", ":/images/farmer-right.png"),
                 rightAvatarSize,
                 QPoint(rightCardsPos.x() + TableLayout::CardWidth + 8, rightAvatarY),
                 false);

    QVector<Card> userCards = userPlayer->getCards().SortCard(Cards::Desc);
    int userCardsX = userCards.isEmpty()
        ? tableWidth() / 2
        : TableLayout::userHandX(tableWidth(), widgets.userAvatarLabel->width(), userCards.size());
    int userCardsY = TableLayout::userCardsY(tableHeight());

    layoutAvatar(widgets.userAvatarLabel,
                 userScoreLabel,
                 avatarPixmap(userPlayer, ":/images/farmer_man_2.png", ":/images/farmer_woman_2.png"),
                 normalAvatarSize,
                 QPoint(qMax(8, userCardsX - normalAvatarSize.width() - 10), userCardsY),
                 true);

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
    if (!turnTimer.isActive()
        || turnTimer.player() == nullptr
        || session.specialAnimationActive()
        || session.showingGameResult()) {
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
    (void)session;

    for (QLabel *label : actionLabels) {
        label->raise();
    }

    widgets.leftAvatarLabel->raise();
    widgets.rightAvatarLabel->raise();
    widgets.userAvatarLabel->raise();
    leftScoreLabel->raise();
    rightScoreLabel->raise();
    userScoreLabel->raise();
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

QLabel *GameSceneRenderer::createActionPixmapLabel(const QPixmap &pixmap,
                                                   const QPoint &pos,
                                                   QWidget *parent,
                                                   bool trackForCleanup)
{
    if (pixmap.isNull()) {
        return nullptr;
    }

    QLabel *label = new QLabel(parent ? parent : widgets.centralWidget);
    label->setPixmap(pixmap);
    label->setFixedSize(pixmap.size());
    label->move(pos);
    label->show();
    label->raise();
    if (trackForCleanup) {
        actionLabels << label;
    }
    return label;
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

QPixmap GameSceneRenderer::avatarPixmap(Player *player,
                                        const QString &farmerMan,
                                        const QString &farmerWoman) const
{
    if (player->getRole() == Player::Lord) {
        return QPixmap(":/images/lord_man_1.png");
    }

    return QPixmap(player->getSex() == Player::Woman ? farmerWoman : farmerMan);
}

QPixmap GameSceneRenderer::rightLordAvatarPixmap(const QSize &targetSize) const
{
    return QPixmap(":/images/lord_man_3.png")
        .copy(138, 183, 855, 1052)
        .scaled(targetSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void GameSceneRenderer::layoutAvatar(QLabel *avatarLabel,
                                     QLabel *scoreLabel,
                                     const QPixmap &pixmap,
                                     const QSize &avatarSize,
                                     const QPoint &avatarPos,
                                     bool scoreAbove) const
{
    avatarLabel->setFixedSize(avatarSize);
    avatarLabel->setPixmap(pixmap);
    avatarLabel->move(avatarPos);

    const int scoreX = avatarPos.x() + (avatarSize.width() - scoreLabel->width()) / 2;
    const int scoreY = scoreAbove
        ? avatarPos.y() - scoreLabel->height() - 4
        : avatarPos.y() + avatarSize.height() + 4;
    scoreLabel->move(scoreX, scoreY);
}

std::array<Player *, 3> GameSceneRenderer::tablePlayers() const
{
    return {
        static_cast<Player *>(game->getRobotLeft()),
        static_cast<Player *>(game->getRobotRight()),
        static_cast<Player *>(game->getUserPlayer()),
    };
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
