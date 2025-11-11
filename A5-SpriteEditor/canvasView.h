/// ------------------------------------------------------------------------------------------------------------------------
/// \authors Chris Ventura, Moon Jang, Noah Miller, Damion Barney
/// \brief This class creates and implements methods used for the drawing canvas present on the Sprite Editing software.
/// \version 11/11/2025 CS 3505-FALL
/// ------------------------------------------------------------------------------------------------------------------------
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

    ///
    /// \brief bucketPaint: the internal logic of the paint bucket tool,
    ///        the selected pixel and all connected pixels of the same color are changed to the replacement color.
    /// \param sx: the x coordinate of the selected pixel.
    /// \param sy: the y coordinate of the selected pixel.
    /// \param target: the initial color of the selected pixel.
    /// \param replace: the new color that the selected pixel and other affected pixels will be given.
    ///
    void bucketPaint(int sx, int sy, QColor& target, QColor& replace);

    ///
    /// \brief replaceColor: the internal logic of the color replacement tool,
    ///        the selected pixel and all other pixels on the canvas of the same color are changed to the replacement color.
    /// \param targetRGB: the initial pixel color to be replaced.
    /// \param replaceRGB: the new color that affected pixels will be given.
    ///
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
