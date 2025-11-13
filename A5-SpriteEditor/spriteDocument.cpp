/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// Code Style Reviewed by: Chris Ventura
/// ----------------------------------------------------------------------------------------------------------------
#include <QFile>
#include <QImage>
#include <QBuffer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QtGlobal>
#include "spriteDocument.h"
#include "frame.h"


SpriteDocument::SpriteDocument(QObject* parent) : QObject(parent) {
}

SpriteDocument::~SpriteDocument() {
    clearAllFrames();
}

int SpriteDocument::width() {
    if (currentFrame()) return currentFrame()->getWidth();
    return 0;
}

int SpriteDocument::height() {
    if (currentFrame()) return currentFrame()->getHeight();
    return 0;
}

void SpriteDocument::setFps(int fps) {
    if (fps < 1) fps = 1;
    if (fps > 60) fps = 60;
    if (fps_ == fps) return;
    fps_ = fps;
    emit fpsChanged(fps_);
}

Frame* SpriteDocument::currentFrame() {
    if (currentIndex_ < 0 || currentIndex_ >= frames_.size()) return nullptr;
    return frames_[currentIndex_];
}

Frame* SpriteDocument::frameAt(int i) {
    if (i < 0 || i >= frames_.size()) return nullptr;
    return frames_[i];
}

void SpriteDocument::newCanvas(int w, int h) {
    Frame* fresh = new Frame(w, h);

    /// Replace current frame with new frame, adjusting frame list as necessary
    if (currentIndex_ < 0 || currentIndex_ >= frames_.size()){
        clearAllFrames();
        frames_.append(fresh);
        currentIndex_ = 0;

        emit frameListChanged();
        emit currentFrameChanged(currentIndex_);
    }
    /// Replace existing frame at current index
    else{
        Frame* old = frames_[currentIndex_];
        frames_[currentIndex_] = fresh;
        delete old;

        emit currentFrameChanged(currentIndex_);
    }

    emit canvasResized(w, h);
}

void SpriteDocument::addFrame() {
    int w = 32, h = 32;
    if (currentFrame()) {
        w = currentFrame()->getWidth();
        h = currentFrame()->getHeight();
    }

    /// Create new frame with same width and height
    Frame* f = new Frame(w, h);
    frames_.append(f);

    /// Select the new frame
    currentIndex_ = frames_.size() - 1;

    /// Update all frames index
    emit frameListChanged();
    emit currentFrameChanged(currentIndex_);
}

void SpriteDocument::removeFrame(int index) {
    /// Validate frame index
    if (index < 0 || index >= frames_.size()) return;

    /// Clear frame if only 1 frame exists
    if (frames_.size() == 1){
        QColor transparent = Qt::transparent;
        frames_[0]->clear(transparent);
        emit currentFrameChanged(0);
        return;
    }

    /// Remove current frame
    Frame* victim = frames_[index];
    frames_.removeAt(index);
    delete victim;

    /// Update frame index to previous frame
    if (index >= frames_.size()){
        index = frames_.size() - 1;
    }
    currentIndex_ = index;

    /// Update all frames index
    emit frameListChanged();
    emit currentFrameChanged(currentIndex_);
}

void SpriteDocument::selectFrame(int index) {
    /// Validate frame index
    if (index < 0 || index >= frames_.size()){
        return;
    }
    if (currentIndex_ == index){
        return;
    }

    /// Update current frame index
    currentIndex_ = index;
    /// update current frame signal
    emit currentFrameChanged(currentIndex_);
}

bool SpriteDocument::saveToJson(const QString& path) {
    if (frames_.isEmpty()){
        return false;
    }

    /// Build json data from Frame settings
    QJsonObject root;
    root["width"]  = frames_.first()->getWidth();
    root["height"] = frames_.first()->getHeight();
    root["fps"]    = fps_;

    /// Convert each frame into array of pixels
    QJsonArray frameArray;
    for (int i = 0; i < frames_.size(); ++i){
        const QImage& img = frames_[i]->image();
        QByteArray arr;
        QBuffer buffer(&arr);
        buffer.open(QIODevice::WriteOnly);
        img.save(&buffer, "PNG");
        /// Converts pixel data to string
        frameArray.append(QString::fromLatin1(arr.toBase64()));
    }
    /// Save json to file
    root["frames"] = frameArray;
    QJsonDocument doc(root);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    file.write(doc.toJson());
    return true;
}

bool SpriteDocument::loadFromJson(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)){
        return false;
    }

    /// Get data from Json file
    const QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()){
        return false;
    }

    /// Set sprite settings from Json
    QJsonObject root = doc.object();
    const int w   = root["width"].toInt(32);
    const int h   = root["height"].toInt(32);
    const int fps = root["fps"].toInt(10);
    setFps(fps);

    /// Clear out any pre-existing frames
    clearAllFrames();

    /// Build each frame from Json data
    QJsonArray arr = root["frames"].toArray();
    for (int i = 0; i < arr.size(); ++i){
        QByteArray ba = QByteArray::fromBase64(arr[i].toString().toLatin1());
        QImage img;
        img.loadFromData(ba, "PNG");

        Frame* f = new Frame(w, h);
        f->image() = img;
        frames_.append(f);
    }

    if (frames_.isEmpty()){
        frames_.append(new Frame(w, h));
    }

    currentIndex_ = 0;

    /// Set view to first frame
    emit frameListChanged();
    emit currentFrameChanged(currentIndex_);
    emit canvasResized(w, h);
    return true;
}

void SpriteDocument::clearAllFrames() {
    qDeleteAll(frames_);
    frames_.clear();
    currentIndex_ = -1;
}
