/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// Code Style Reviewed by: Noah Miller
/// ----------------------------------------------------------------------------------------------------------------
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QStack>
#include <algorithm>
#include "canvasView.h"

CanvasView::CanvasView(QWidget *parent)
    : QWidget(parent),
    frame_(nullptr),
    zoom_(20),
    color_(Qt::black),
    mode_(Draw),
    drawing_(false)
{
    setMouseTracking(true);
    setAutoFillBackground(true);
    setBackgroundRole(QPalette::Base);
}

void CanvasView::setFrame(Frame *f)
{
    frame_ = f;
    update();
}

void CanvasView::setZoom(int z)
{
    zoom_ = std::clamp(z, 2, 64);
    update();
}

int CanvasView::zoom()
{
    return zoom_;
}

void CanvasView::setDrawColor(QColor &c)
{
    color_ = c;
}

void CanvasView::setMode(Mode m)
{
    mode_ = m;
}

CanvasView::Mode CanvasView::getMode()
{
    return mode_;
}

void CanvasView::paintEvent(QPaintEvent * /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, false);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);

    if (!frame_)
        return;

    const int W = frame_->getWidth();
    const int H = frame_->getHeight();
    const int targetW = W * zoom_;
    const int targetH = H * zoom_;

    const QColor c1(200, 200, 200);
    const QColor c2(240, 240, 240);
    for (int y = 0; y < H; ++y)
    {
        for (int x = 0; x < W; ++x)
        {
            const bool even = ((x + y) & 1) == 0;
            p.fillRect(x * zoom_, y * zoom_, zoom_, zoom_, even ? c1 : c2);
        }
    }

    /// Setup onion skin underlay on frame
    if (onionSkin_ && onionFrame_)
    {
        QImage onionSkin = onionFrame_->image().convertToFormat(QImage::Format_ARGB32);
        QPainter tp(&onionSkin);
        tp.setCompositionMode(QPainter::CompositionMode_SourceIn);
        tp.fillRect(onionSkin.rect(), QColor(100, 255, 100, 60));
        tp.end();
        p.drawImage(QRect(0, 0, targetW, targetH), onionSkin);
    }

    /// draw current image
    QImage &img = frame_->image();
    p.drawImage(QRect(0, 0, targetW, targetH), img, img.rect(), Qt::NoFormatConversion);
}

void CanvasView::mousePressEvent(QMouseEvent *event)
{
    if (!frame_)
        return;

    /// Bucket Fill Mode
    if (mode_ == Bucket)
    {
        QPointF pos = event->pos();
        QPoint pix = pixelFromMouse(pos);
        QColor replacement = color_;
        QColor target = frame_->pixelColor(pix.x(), pix.y());

        if (target == replacement)
            return;

        bucketPaint(pix.x(), pix.y(), target, replacement);
        update();
        return;
    }

    /// Color Replacer Mode
    if (mode_ == Replace)
    {
        QPointF pos = event->pos();
        QPoint pix = pixelFromMouse(pos);
        QColor replacement = color_;
        QColor target = frame_->pixelColor(pix.x(), pix.y());

        if (target == replacement)
            return;

        /// Replace all instances of target color with replacement color
        replaceColor(target, replacement);
        update();
        return;
    }

    /// Draw on when left click is pressed
    if (event->button() == Qt::LeftButton)
        mode_ = Draw;
    /// Erase on when right click is pressed
    else if (event->button() == Qt::RightButton)
        mode_ = Erase;

    drawing_ = true;
    mouseMoveEvent(event);
}

void CanvasView::mouseMoveEvent(QMouseEvent *event)
{
    if (!frame_ || !drawing_)
        return;

    QPointF pos = event->pos();

    QPoint pix = pixelFromMouse(pos);

    /// Ensure pixel is within bounds of canvas
    if (pix.x() < 0 || pix.y() < 0 || pix.x() >= frame_->getWidth() || pix.y() >= frame_->getHeight())
    {
        return;
    }

    /// Draw or Erase based on current mode
    if (mode_ == Draw)
    {
        QColor c = color_;
        frame_->setPixel(pix.x(), pix.y(), c);
    }
    else if (mode_ == Erase)
    {
        QColor transparent = Qt::transparent;
        frame_->setPixel(pix.x(), pix.y(), transparent);
    }
    update();
}

void CanvasView::mouseReleaseEvent(QMouseEvent * /*event*/)
{
    drawing_ = false;
}

void CanvasView::wheelEvent(QWheelEvent *event)
{
    int delta = event->angleDelta().y();
    int step = 0;

    /// Zoom in or out based on wheel scroll direction
    if (delta > 0)
        step = +2;
    else if (delta < 0)
        step = -2;

    /// Apply zoom change
    if (step != 0)
    {
        int newZoom = std::clamp(zoom_ + step, 2, 64);
        /// Only set zoom if it has changed
        if (newZoom != zoom_)
        {
            setZoom(newZoom);
        }
        event->accept();
        return;
    }

    event->ignore();
}

QPoint CanvasView::pixelFromMouse(QPointF &pos)
{
    if (!frame_)
        return {-1, -1};
    const int px = int(pos.x()) / zoom_;
    const int py = int(pos.y()) / zoom_;
    return {px, py};
}

double CanvasView::scaleX()
{
    if (!frame_ || frame_->getWidth() <= 0)
        return 1.0;
    return double(width()) / double(frame_->getWidth());
}

double CanvasView::scaleY()
{
    if (!frame_ || frame_->getHeight() <= 0)
        return 1.0;
    return double(height()) / double(frame_->getHeight());
}

void CanvasView::bucketPaint(int sx, int sy, QColor &targetRGB, QColor &replaceRGB)
{
    if (!frame_)
        return;
    QImage &img = frame_->image();
    int width = frame_->getWidth(), height = frame_->getHeight();

    /// Translate QColor parameters into QRgbs, necessary for later code.
    QRgb targetRgb = targetRGB.rgba();
    QRgb replRgb = replaceRGB.rgba();
    if (targetRgb == replRgb)
        return;

    /// Check if selected pixel is within the bounds of the canvas, and that the target color is the same as the replacement color.
    /// Method ends early if either is false.
    if (sx < 0 || sy < 0 || sx >= width || sy >= height)
        return;
    if (img.pixel(sx, sy) != targetRgb)
        return;

    /// Create stack for storing unchecked pixels.
    QStack<QPoint> st;
    st.push(QPoint(sx, sy));
    img.setPixelColor(sx, sy, replaceRGB);

    /// When the stack is empty, there are no remaining neighboring pixels of the target color.
    while (!st.isEmpty())
    {
        QPoint p = st.pop();
        int x = p.x(), y = p.y();

        /// Get neighboring pixels' coordinates.
        int nx[4] = {x + 1, x - 1, x, x};
        int ny[4] = {y, y, y + 1, y - 1};

        /// Check all neighboring pixels, if they're within bounds and match the target color, replace their color and add them to the stack.
        for (int i = 0; i < 4; ++i)
        {
            int xx = nx[i], yy = ny[i];
            if (xx < 0 || yy < 0 || xx >= width || yy >= height)
                continue;
            if (img.pixel(xx, yy) == targetRgb)
            {
                img.setPixelColor(xx, yy, replaceRGB);
                st.push(QPoint(xx, yy));
            }
        }
    }
}

void CanvasView::replaceColor(QColor &targetRGB, QColor &replaceRGB)
{
    QImage &image = frame_->image();
    int width = frame_->getWidth(), height = frame_->getHeight();

    /// Translate QColor parameters into QRgbs, necessary for later code.
    QRgb targetRgb = targetRGB.rgba();
    QRgb replRgb = replaceRGB.rgba();
    if (targetRgb == replRgb)
        return;

    /// Iterate through every pixel on the canvas, check and replace only pixels matching the target color.
    for (int ix = 0; ix < width; ix++)
    {
        for (int iy = 0; iy < height; iy++)
        {
            if (image.pixel(ix, iy) == targetRgb)
            {
                image.setPixelColor(ix, iy, replRgb);
            }
        }
    }
}

void CanvasView::setOnionSkin(bool active)
{
    onionSkin_ = active;
    update();
}

void CanvasView::setOnionFrame(Frame *f)
{
    onionFrame_ = f;
    update();
}
