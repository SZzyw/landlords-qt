#include "gamescenewidgets.h"

GameSceneWidgets::GameSceneWidgets()
    : centralWidget(nullptr)
    , buttonGroup(nullptr)
    , leftAvatarLabel(nullptr)
    , rightAvatarLabel(nullptr)
    , userAvatarLabel(nullptr)
{
}

GameSceneWidgets::GameSceneWidgets(QWidget *centralWidget,
                                   ButtonGroup *buttonGroup,
                                   QLabel *leftAvatarLabel,
                                   QLabel *rightAvatarLabel,
                                   QLabel *userAvatarLabel)
    : centralWidget(centralWidget)
    , buttonGroup(buttonGroup)
    , leftAvatarLabel(leftAvatarLabel)
    , rightAvatarLabel(rightAvatarLabel)
    , userAvatarLabel(userAvatarLabel)
{
}
