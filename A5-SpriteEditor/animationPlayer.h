/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief     This class creates and implements methods used for the animation player in the Sprite Editing software.
///
/// Code Style Reviewed by: Moon Jang
/// ----------------------------------------------------------------------------------------------------------------
#ifndef ANIMATION_PLAYER_H
#define ANIMATION_PLAYER_H

#include <QObject>
#include <QPixmap>
#include <QTimer>
#include <QSize>
#include "spriteDocument.h"

/// @brief The AnimationPlayer class handles playback of the sprite animation.
class AnimationPlayer : public QObject
{
    Q_OBJECT
public:
    /// @brief Constructor for AnimationPlayer class.
    /// @param doc The sprite document to play
    /// @param parent The parent QObject
    explicit AnimationPlayer(SpriteDocument* doc, QObject* parent = nullptr);

    /// @brief starts the preview animation when button is clicked.
    void start();

    /// @brief stops/pauses the preview animation when button is clicked.
    void stop();

    /// @brief Checks if the animation is currently playing.
    /// @return true if playing, false otherwise
    bool isPlaying() { return playing_; }

    /// @brief adjusts preview playback speed.
    /// @param fps: fps to play preview playback at.
    void setFps(int fps);

    /// @brief Gets the current frames per second (FPS) setting.
    /// @return current frame rate in frames per second
    int fps() { return fps_; }

    /// @brief Sets the target size for the animation frames.
    /// @param sz The target size
    void setTargetSize(const QSize& sz) { targetSize_ = sz; }

signals:
    /// @brief Signal emitted when a new frame pixmap is ready.
    /// @param pm The pixmap of the current frame
    void framePixmapReady(const QPixmap& pm);

private slots:
    /// @brief Slot called on each timer tick to update the animation frame.
    void onTick();

private:
    SpriteDocument* doc_ = nullptr; /// The sprite document being played.
    QTimer* timer_ = nullptr; /// how fast the frames should be displayed after each other.
    bool playing_ = false; /// bool check if preview animation is playing.

    int fps_ = 10; /// how fast the frames should be displayed (Frames per second).
    int playIndex_ = 0; /// current frame index being played.
    QSize targetSize_; /// The target size for the animation frames.
};

#endif // ANIMATION_PLAYER_H
