/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief      This class creates and implements methods used for the frame which houses the canvas on the Sprite
///             Editing software.
///
/// Code Style Reviewed by: Moon Jang
/// ----------------------------------------------------------------------------------------------------------------
#ifndef FRAME_H
#define FRAME_H

#include <QImage>
#include <QColor> 

/// @brief The Frame class represents a single frame in the sprite editing software.
class Frame {
public:
    /// @brief Constructor for Frame class.
    Frame();

    /// @brief Constructor for Frame class with specified width and height.
    /// @param width The width of the frame
    /// @param height The height of the frame
    Frame(int width, int height);

    /// @brief Destructor for Frame class.
    ~Frame();

    /// @brief Gets the width of the frame.
    /// @return Width of the frame
    int getWidth();

    /// @brief Gets the height of the frame.
    /// @return Height of the frame
    int getHeight();

    /// @brief Gets the color of the pixel at (x, y).
    /// @param x x coordinate of the pixel
    /// @param y y coordinate of the pixel
    /// @return The color of the pixel at (x, y)
    QColor pixelColor(int x, int y);

    /// @brief Sets the color of the pixel at (x, y).
    /// @param x x coordinate of the pixel
    /// @param y y coordinate of the pixel
    /// @param color The color to set the pixel to
    void setPixel(int x, int y, QColor &color);

    /// @brief Clears the frame with the specified fill color.
    /// @param fill The color to fill the frame with
    void clear(QColor &fill);

    /// @brief Resizes the frame to the specified width and height.
    /// @param w Width of the frame
    /// @param h Height of the frame
    void resize(int w, int h);

    /// @brief Gets a reference to the underlying QImage of the frame.
    /// @return Image reference
    QImage &image();

private:
    QImage image_; /// The image representing the frame.
};

#endif // FRAME_H
