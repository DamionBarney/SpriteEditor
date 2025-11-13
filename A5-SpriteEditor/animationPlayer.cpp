/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// Code Style Reviewed by: Moon Jang
/// ----------------------------------------------------------------------------------------------------------------
#include <QPixmap>
#include <QImage>
#include <QtGlobal>
#include "animationPlayer.h"
#include "spriteDocument.h"
#include "frame.h"

AnimationPlayer::AnimationPlayer(SpriteDocument* doc, QObject* parent)
    : QObject(parent), doc_(doc), timer_(new QTimer(this))
{
    setFps(fps_);

    /// Connect timer timeout to onTick slot
    connect(timer_, &QTimer::timeout, this, &AnimationPlayer::onTick);
}

void AnimationPlayer::start() {
    if (!doc_ || playing_) return;

    playIndex_ = doc_->currentFrameIndex();
    /// Ensure playIndex_ is within valid range
    if (playIndex_ < 0 || playIndex_ >= doc_->frameCount()) {
        playIndex_ = 0;
    }

    if (doc_->frameCount() == 0) return;

    playing_ = true;
    timer_->start();

    /// Immediately show the first frame
    onTick();
}

void AnimationPlayer::stop() {
    if (!playing_) return;
    playing_ = false;
    timer_->stop();
}

bool AnimationPlayer::isPlaying() {
    return playing_;
}

void AnimationPlayer::setFps(int fps) {
    /// Clamp fps to valid range
    if (fps < 1) fps = 1;
    if (fps > 60) fps = 60;
    fps_ = fps;
    /// Update timer interval
    timer_->setInterval(1000 / fps_);
}

int AnimationPlayer::fps() {
    return fps_;
}

void AnimationPlayer::setTargetSize(const QSize& size) {
    targetSize_ = size;
}

void AnimationPlayer::onTick() {
    /// Check if document is valid and has frames
    if (!doc_ || doc_->frameCount() == 0) {
        stop();
        return;
    }

    /// Advance to next frame
    playIndex_ = (playIndex_ + 1) % doc_->frameCount();

    /// Get current frame
    Frame* f = doc_->frameAt(playIndex_);
    if (!f) return;

    const QImage& img = f->image();

    QPixmap pm = QPixmap::fromImage(img);

    /// Scale pixmap if target size is set
    if (targetSize_.isValid()) {
        pm = pm.scaled(targetSize_, Qt::KeepAspectRatio, Qt::FastTransformation);
    }

    /// Emit signal with the new frame pixmap
    emit framePixmapReady(pm);
}
