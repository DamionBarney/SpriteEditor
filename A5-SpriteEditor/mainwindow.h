/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
///
/// @brief      This class creates and implements methods used for the drawing canvas, and UI buttons present on the
///             Sprite Editing software.
/// ----------------------------------------------------------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include "canvasView.h"
#include "frame.h"
#include <QPushButton>
#include <QSlider>
#include <QColorDialog>
#include <QTimer>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

/// @brief The MainWindow class represents the main window of the sprite editing software.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// @brief Constructor for MainWindow class.
    /// @param parent The parent widget
    explicit MainWindow(QWidget *parent = nullptr);

    /// @brief Destructor for MainWindow class.
    ~MainWindow();

private slots:
    /// @brief Slot for handling zoom in button click.
    void onZoomIn();

    /// @brief Slot for handling zoom out button click.
    void onZoomOut();

    /// @brief Slot for handling apply canvas button click.
    void on_applyCanvasButton_clicked();

    /// @brief Slot for handling preview button click.
    void onPreviewClicked();

    /// @brief Slot for handling animation timer tick.
    void onAnimTick();

    /// @brief Slot for handling FPS change.
    /// @param v New FPS value
    void onFpsChanged(int v);

private:
    /// @brief Sets up the canvas within its host widget.
    void setupCanvasIntoHost();

    /// @brief Sets up connections for zoom controls.
    void setupZoomControls();

    /// @brief Applies the specified zoom level to the canvas.
    /// @param z The zoom level
    void applyZoom(int z);

    /// @brief Creates a new canvas with the specified width and height.
    /// @param w Width of the canvas
    void newCanvas(int w, int h);

    /// @brief Sets up connections for color selection for drawing.
    void setupColorPicker();

    /// @brief Sets up connections for frame adding and removal.
    void setupFrameControls();

    /// @brief Adds frame to list of frames and displays new frame.
    void addFrame();

    /// @brief Removes frame from list and displays previous frame.
    void removeFrame();

    /// @brief selects frame in list of frames to display that selected frame.
    /// @param row
    void selectFrameList(int row);

    /// @brief Sets up connections for bucket fill and color replace tools.
    void setupBucketAndReplaceToolControl();

    /// @brief sets up the connections needed for preview animation functionality.
    void setupPreviewAnimation();

    /// @brief starts the preview animation when button is clicked.
    void startPreview();

    /// @brief stops/pauses the preview animation when button is clicked.
    void stopPreview();

    /// @brief adjusts preview playback speed.
    /// @param fps: fps to play preview playback at.
    void applyFps(int fps);

    /// @brief Sets up connections for save and load buttons.
    void setupSaveLoad();

    /// @brief Saves the current sprite project to a JSON file.
    void save();

    /// @brief Loads a sprite project from a JSON file.
    void load();

    /// @brief Sets up connections for onion skin button and method.
    void setupOnionSkin();

    /// @brief Displays onion-skinned frame under current displayed frame.
    ///        onion-skinned frame is a lighter green color.
    void onionSkin();

private:
    Ui::MainWindow *ui; /// The UI object for the main window.

    CanvasView *canvas_; /// The canvas view for drawing.
    Frame *frame_;       /// The current frame being edited.

    int zoom_ = 20;            /// The current zoom level.
    QColor color_ = Qt::black; /// The current drawing color.

    QPushButton *btnZoomIn_;  /// Zoom in button.
    QPushButton *btnZoomOut_; /// Zoom out button.

    QColorDialog *colorDialog_ = nullptr; /// Color dialog object.
    QVector<Frame *> frames_;             /// List of frames.

    int currentFrame_ = 0; /// Index of current frame.

    /// how fast the frames should be displayed after each other.
    QTimer *animTimer_ = nullptr;

    /// bool check if preview animation is playing.
    bool playing_ = false;

    /// how fast the frames should be displayed (Frames per second).
    int fps_ = 10;

    /// label for previewed frames to be displayed.
    QLabel *previewLabel_;

    int previewIndex_ = 0; /// current index of previewed frame.

    bool bucketActive_ = false;  /// bool to check if bucket tool is active.
    bool replaceActive_ = false; /// bool to check if replace tool is active.

    /// Checks to see if onion-skin feature is active.
    bool onionSkinOn_ = false;
};
#endif // MAINWINDOW_H
