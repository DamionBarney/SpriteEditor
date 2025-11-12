/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// @brief      This class creates and implements methods used for the drawing canvas, and UI buttons present on the
///             Sprite Editing software.
///
/// Code Style Reviewed by: Damion Barney
/// ----------------------------------------------------------------------------------------------------------------
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QColor>
#include <QLabel>
#include <QColorDialog>
#include "spriteDocument.h"
#include "animationPlayer.h"
#include "canvasView.h"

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
    void zoomIn();

    /// @brief Slot for handling zoom out button click.
    void zoomOut();

    /// @brief Slot for handling apply canvas button click.
    void applyCanvasButtonClicked();

    /// @brief Slot for handling preview button click.
    void previewClicked();

    /// @brief Slot for handling FPS change.
    /// @param v New FPS value
    void fpsChanged(int v);

    void selectFrameList(int row);

private:
    /// @brief Sets up the canvas within its host widget.
    void setupCanvasIntoHost();

    /// @brief Sets up connections for zoom controls.
    void setupZoomControls();

    /// @brief Sets up connections for color selection for drawing.
    void setupColorPicker();

    /// @brief Sets up connections for frame adding and removal.
    void setupFrameControls();

    /// @brief Sets up connections for bucket fill and color replace tools.
    void setupBucketReplaceTool();

    /// @brief sets up the connections needed for preview animation functionality.
    void setupPreviewAnimation();

    /// @brief Sets up connections for save and load buttons.
    void setupSaveLoad();

    /// @brief Sets up connections for onion skin button and method.
    void setupOnionSkin();

    /// @brief Applies the zoom level to the canvas.
    /// @param z The zoom level
    void applyZoom(int z);

    /// @brief Applies the FPS setting to the document and animation player.
    /// @param fps The frames per second value
    void applyFps(int fps);

    /// @brief Starts the preview animation playback.
    void startPreview();

    /// @brief Stops the preview animation playback.
    void stopPreview();

    /// @brief Displays onion-skinned frame under current displayed frame.
    ///        onion-skinned frame is a lighter green color.
    void onionSkin();

    /// @brief Refreshes the frame list UI to reflect current frames in the document.
    void refreshFrameListUI();

private:
    Ui::MainWindow *ui; /// The UI object for the main window.

    SpriteDocument* doc_ = nullptr; /// The sprite document being edited.
    AnimationPlayer* player_ = nullptr; /// The animation player for previewing animations.

    CanvasView *canvas_ = nullptr; /// The canvas view for drawing.
    QLabel *previewLabel_ = nullptr; /// label for previewed frames to be displayed.

    int zoom_ = 20; /// The current zoom level.
    QColor color_ = Qt::black; /// The current drawing color.
    bool playing_ = false; /// bool check if preview animation is playing.
    bool onionSkinOn_ = false; /// Checks to see if onion-skin feature is active.
};
#endif // MAINWINDOW_H
