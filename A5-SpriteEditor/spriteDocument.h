/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief     This class creates and implements methods used for the sprite document which houses frames, canvas size,
///            and fps on the Sprite Editing software.
///
/// Code Style Reviewed by: Chris Ventura
/// ----------------------------------------------------------------------------------------------------------------
#ifndef SPRITEDOCUMENT_H
#define SPRITEDOCUMENT_H

#include <QObject>
#include <QVector>
#include <QString>
#include "frame.h"

/// @brief The SpriteDocument class represents the document containing frames and settings for the sprite editing software.
class SpriteDocument : public QObject {
    Q_OBJECT
public:
    /// @brief Constructor for SpriteDocument class.
    /// @param parent The parent QObject
    explicit SpriteDocument(QObject* parent = nullptr);

    /// @brief Destructor for SpriteDocument class.
    ~SpriteDocument();

    /// @brief Gets the width of the canvas.
    /// @return width of the canvas
    int width();

    /// @brief Gets the height of the canvas.
    /// @return height of the canvas
    int height();

    /// @brief Gets the frames per second (FPS) setting.
    /// @return frame rate in frames per second
    int fps() { return fps_; }

    /// @brief Sets the frames per second (FPS) setting.
    /// @param fps New frame rate in frames per second
    void setFps(int fps);

    /// @brief Gets the number of frames in the document.
    /// @return number of frames
    int frameCount() { return frames_.size(); }

    /// @brief Gets the index of the currently selected frame.
    /// @return current frame index
    int currentFrameIndex() { return currentIndex_; }

    /// @brief Gets a pointer to the currently selected frame.
    /// @return pointer to the current frame
    Frame* currentFrame();

    /// @brief Gets a pointer to the frame at the specified index.
    /// @param i Index of the frame
    /// @return pointer to the frame at index i
    Frame* frameAt(int i);

    /// @brief Creates a new canvas with the specified width and height.
    /// @param w Width of the new canvas
    /// @param h Height of the new canvas
    void newCanvas(int w, int h);

    /// @brief Adds frame to list of frames and displays new frame.
    void addFrame();

    /// @brief Removes frame from list and displays previous frame.
    void removeFrame(int index);

    /// @brief selects frame in list of frames to display that selected frame.
    /// @param index Index of the frame to select
    void selectFrame(int index);

    /// @brief Saves the sprite document to a JSON file.
    /// @param path File path to save the JSON
    /// @return true if save was successful, false otherwise
    bool saveToJson(const QString& path);

    /// @brief Loads the sprite document from a JSON file.
    /// @param path File path to load the JSON from
    /// @return true if load was successful, false otherwise
    bool loadFromJson(const QString& path);

signals:
    /// @brief Signal emitted when the frame list changes.
    void frameListChanged();

    /// @brief Signal emitted when the current frame changes.
    /// @param idx index of the new current frame
    void currentFrameChanged(int idx);

    /// @brief Signal emitted when the FPS changes.
    /// @param fps New frames per second value
    void fpsChanged(int fps);

    /// @brief Signal emitted when the canvas is resized.
    /// @param w new width of the canvas
    /// @param h new height of the canvas
    void canvasResized(int w, int h);

private:
    /// @brief Clears all frames from the document.
    void clearAllFrames();

private:
    QVector<Frame*> frames_; /// List of frames
    int currentIndex_ = -1; /// Index of the currently selected frame
    int fps_ = 10; /// how fast the frames should be displayed (Frames per second).
};


#endif // SPRITEDOCUMENT_H
