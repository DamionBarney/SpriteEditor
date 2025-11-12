/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief      This class creates and implements methods used for the drawing canvas present on the Sprite Editing
///             software.
///
/// Code Style Reviewed by: Noah Miller
/// ----------------------------------------------------------------------------------------------------------------
#ifndef CANVASVIEW_H
#define CANVASVIEW_H

#include <QWidget>
#include <QColor>
#include "frame.h"

/// @brief The CanvasView class represents the drawing canvas in the sprite editing software.
class CanvasView : public QWidget {
    Q_OBJECT

public:
    /// @brief Constructor for CanvasView class.
    /// @param parent The parent widget
    explicit CanvasView(QWidget *parent = 0);

    /// @brief Sets the current frame to be displayed and edited on the canvas.
    /// @param f The frame to set
    void setFrame(Frame *f);

    /// @brief Sets the zoom level of the canvas.
    /// @param z The zoom level
    void setZoom(int z);

    /// @brief Gets the current zoom level of the canvas.
    /// @return Current zoom level
    int zoom();

    /// @brief Sets the drawing color for the canvas.
    /// @param c The color to set
    void setDrawColor(QColor &c);

    /// @brief Mode enum for different drawing modes.
    enum Mode { Draw, Erase, Bucket, Replace };

    /// @brief Sets the current drawing mode.
    /// @param m The mode to set
    void setMode(Mode m);

    /// @brief Gets the current drawing mode.
    /// @return The current drawing mode
    Mode getMode();

    /// @brief Updates frame if onion-skinning is active.
    /// @param active checks if onion skin feature is active.
    void setOnionSkin(bool active);

    /// @brief Sets the frame to be used for onion-skinning.
    /// @param f The frame to set for onion-skinning
    void setOnionFrame(Frame *f);

protected:
    /// @brief Handles the paint event for the canvas.
    /// @param event The paint event
    void paintEvent(QPaintEvent *event);

    /// @brief Handles mouse press, move, and release events for drawing on the canvas.
    /// @param event The mouse event
    void mousePressEvent(QMouseEvent *event);

    /// @brief Handles mouse move events for drawing on the canvas.
    /// @param event The mouse event
    void mouseMoveEvent(QMouseEvent *event);

    /// @brief Handles mouse release events for drawing on the canvas.
    /// @param event The mouse event
    void mouseReleaseEvent(QMouseEvent *event);

    /// @brief Handles mouse wheel events for zooming in and out on the canvas.
    /// @param event The wheel event
    void wheelEvent(QWheelEvent *event);

private:

    /// @brief Converts mouse position to pixel coordinates on the canvas.
    /// @param pos The mouse position
    /// @return Coordinates of the pixel corresponding to the mouse position
    QPoint pixelFromMouse(QPointF &pos);

    /// @brief The internal logic of the paint bucket tool,
    ///        the selected pixel and all connected pixels of the same color are changed to the replacement color.
    /// @param sx The x coordinate of the selected pixel
    /// @param sy The y coordinate of the selected pixel
    /// @param target The initial color of the selected pixel
    /// @param replace The new color that the selected pixel and other affected pixels will be given
    void bucketPaint(int sx, int sy, QColor &target, QColor &replace);

    /// @brief The internal logic of the color replacement tool,
    ///        the selected pixel and all other pixels on the canvas of the same color are changed to the replacement color.
    /// @param targetRGB The initial pixel color to be replaced
    /// @param replaceRGB The new color that affected pixels will be given
    void replaceColor(QColor &targetRGB, QColor &replaceRGB);

    /// @brief Gets the scaling factor in the x direction based on the current zoom level.
    /// @return The scaling factor in the x direction
    double scaleX();

    /// @brief Gets the scaling factor in the y direction based on the current zoom level.
    /// @return The scaling factor in the y direction
    double scaleY();

private:
    Frame *frame_;                /// The current frame being displayed and edited.
    int zoom_;                    /// The current zoom level.
    QColor color_;                /// The current drawing color.
    Mode mode_;                   /// The current drawing mode.
    bool drawing_;                /// Indicates if the user is currently drawing.
    bool onionSkin_ = false;      /// checks if onion-skin method is active
    Frame *onionFrame_ = nullptr; /// previous onion frame (onion-skinned frame)
};

#endif // CANVASVIEW_H
