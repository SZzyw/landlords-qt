#ifndef MUSICCONTROLLER_H
#define MUSICCONTROLLER_H

#include <QObject>
#include <QMediaPlayer>
#include <QUrl>

class GameSession;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
class QAudioOutput;
#endif

// 这个文件定义音乐控制器。
// 它根据游戏阶段切换欢迎音乐、对局循环音乐和输赢音效。
class MusicController : public QObject
{
public:
    // 构造音乐控制器，并初始化播放器。
    explicit MusicController(QObject *parent = nullptr);

    // 根据当前会话状态同步应该播放的音乐。
    void sync(const GameSession &session);

private:
    // 当前项目中支持的音乐提示类型。
    enum Cue {
        None,        // 不播放任何音乐。
        WelcomeLoop, // 开始界面循环音乐。
        NormalLoop,  // 对局阶段循环音乐。
        WinOnce,     // 胜利音效，播放一次。
        LoseOnce,    // 失败音效，播放一次。
    };

    // 切换并播放指定音乐提示。
    void playCue(Cue cue);

    // 返回指定提示对应的音频资源路径。
    QUrl cueUrl(Cue cue) const;

    // 判断指定提示是否应该循环播放。
    bool cueShouldLoop(Cue cue) const;

    // 停止当前播放内容。
    void stop();

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // 在 Qt 5 下处理单次播放结束后的循环逻辑。
    void handleMediaStatusChanged(QMediaPlayer::MediaStatus status);
#endif

    // 实际负责播放音频的播放器对象。
    QMediaPlayer *player;

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    // Qt 6 下的音频输出对象。
    QAudioOutput *audioOutput;
#endif

    // 当前正在使用的音乐提示类型。
    Cue currentCue = None;

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Qt 5 下记录当前提示是否需要手动循环。
    bool loopCurrentCue = false;
#endif
};

#endif // MUSICCONTROLLER_H
