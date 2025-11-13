/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// Code Style Reviewed by: Moon Jang
/// ----------------------------------------------------------------------------------------------------------------
#include "Frame.h"

namespace {
const int defaultWidth = 32;
const int defaultHeight = 32;
}

Frame::Frame() : image_(defaultWidth, defaultHeight, QImage::Format_ARGB32) {
    image_.fill(Qt::transparent);
}

Frame::Frame(int width, int height)  : image_(width, height, QImage::Format_ARGB32) {
    image_.fill(Qt::transparent);
}

Frame::~Frame() = default;

int Frame::getWidth() {
    return image_.width();
}

int Frame::getHeight() {
    return image_.height();
}

QColor Frame::pixelColor(int x, int y) {
    if (x < 0 || y < 0 || x >= image_.width() || y >= image_.height()) {
        return Qt::transparent;
    }
    return image_.pixelColor(x, y);
}

void Frame::setPixel(int x, int y, QColor& color) {
    if (x < 0 || y < 0 || x >= image_.width() || y >= image_.height()) {
        return;
    }
    image_.setPixelColor(x, y, color);
}

void Frame::clear(QColor& fill) {
    image_.fill(fill);
}

void Frame::resize(int w, int h) {
    if (w < 1 || h < 1) return;
    image_ = QImage(w, h, QImage::Format_ARGB32);
    image_.fill(Qt::transparent);
}

QImage& Frame::image() {
    return image_;
}

