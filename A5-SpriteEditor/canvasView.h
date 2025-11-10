#ifndef CANVASVIEW_H
#define CANVASVIEW_H

#include <QWidget>
#include <QColor>
#include "frame.h"

class CanvasView : public QWidget {
    Q_OBJECT
public:
    explicit CanvasView(QWidget *parent = 0);

    void setFrame(Frame *f);

    void setZoom(int z);
    int  zoom();

    void setDrawColor(QColor& c);
    enum Mode { Draw, Erase, Bucket, Replace };
    void setMode(Mode m);
    Mode getMode();

    ///
    /// \brief setOnionSkin: updates frame if onion-skinning is active.
    /// \param active: checks if onion skin feature is active.
    ///
    void setOnionSkin(bool active);

    ///
    /// \brief setOnionFrame: sets up the previous frame (onion-skinned frame) to be displayed
    ///        under the current frame.
    /// \param f: previous (onion-skinned) frame.
    ///
    void setOnionFrame(Frame* f);

protected:
    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void wheelEvent(QWheelEvent *event);

private:
    QPoint pixelFromMouse(QPointF& pos);
    void bucketPaint(int sx, int sy, QColor& target, QColor& replace);
    void replaceColor(QColor& targetRGB, QColor& replaceRGB);

    double scaleX();
    double scaleY();

private:
    Frame* frame_;
    int    zoom_;
    QColor color_;
    Mode   mode_;
    bool   drawing_;
    /// checks if onion-skin method is active
    bool onionSkin_ = false;
    /// previous onion frame (onion-skinned frame)
    Frame* onionFrame_ = nullptr;
};

#endif // CANVASVIEW_H
