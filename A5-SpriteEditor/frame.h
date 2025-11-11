/// ------------------------------------------------------------------------------------------------------------------------
/// \authors Chris Ventura, Moon Jang, Noah Miller, Damion Barney
/// \brief This class creates and implements methods used for the frame which houses the canvas on the Sprite Editing software.
/// \version 11/11/2025 CS 3505-FALL
/// ------------------------------------------------------------------------------------------------------------------------
#ifndef FRAME_H
#define FRAME_H

#include <QImage>
#include <QColor>

class Frame {
public:
    Frame();
    Frame(int width, int height);
    ~Frame();

    int getWidth();
    int getHeight();

    QColor pixelColor(int x, int y);
    void   setPixel(int x, int y, QColor& color);

    void   clear(QColor& fill);
    void   resize(int w, int h);

    QImage& image();

private:
    QImage image_;
};

#endif // FRAME_H
