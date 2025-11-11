/// ------------------------------------------------------------------------------------------------------------------------
/// \authors Chris Ventura, Moon Jang, Noah Miller, Damion Barney
/// \brief This class creates and implements methods used for the drawing canvas, and UI buttons present on the Sprite Editing software.
/// \version 11/11/2025 CS 3505-FALL
/// ------------------------------------------------------------------------------------------------------------------------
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
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onZoomIn();
    void onZoomOut();
    void on_applyCanvasButton_clicked();

    void onPreviewClicked();
    void onAnimTick();
    ///
    /// \brief onFpsChanged: changes previewed playback of frames.
    /// \param v: fps
    ///
    void onFpsChanged(int v);

private:
    void setupCanvasIntoHost();
    void setupZoomControls();
    void applyZoom(int z);
    void newCanvas(int w, int h);
    ///
    /// \brief setupColorPicker: Sets up connections for color selection for drawing.
    ///
    void setupColorPicker();

    ///
    /// \brief setupFrameControls: Sets up connections for frame adding and removal.
    ///
    void setupFrameControls();

    ///
    /// \brief addFrame: Adds frame to list of frames and displays new frame.
    ///
    void addFrame();

    ///
    /// \brief removeFrame: Removes frame from list and displays previous frame.
    ///
    void removeFrame();
    ///
    /// \brief selectFrameList: selects frame in list of frames to display that selected frame.
    /// \param row
    ///
    void selectFrameList(int row);
    void setupBucketAndReplaceToolControl();

    ///
    /// \brief setupPreviewAnimation: sets up the connections needed for preview animation functionality.
    ///
    void setupPreviewAnimation();
    ///
    /// \brief startPreview: starts the preview animation when button is clicked.
    ///
    void startPreview();
    ///
    /// \brief stopPreview: stops/pauses the preview animation when button is clicked.
    ///
    void stopPreview();
    ///
    /// \brief applyFps: adjusts preview playback speed.
    /// \param fps: fps to play preview playback at.
    ///
    void applyFps(int fps);
    void setupSaveLoad();
    void save();
    void load();

    ///
    /// \brief setupOnionSkin: Sets up connections for onion skin button and method.
    ///
    void setupOnionSkin();

    ///
    /// \brief onionSkin: Displays onion-skinned frame under current displayed frame.
    ///        onion-skinned frame is a lighter green color.
    void onionSkin();


private:
    Ui::MainWindow *ui;

    CanvasView* canvas_;
    Frame* frame_;

    int zoom_ = 20;
    QColor color_ = Qt::black;

    QPushButton* btnZoomIn_;
    QPushButton* btnZoomOut_;

    /// Color dialog object.
    QColorDialog* colorDialog_ = nullptr;

    /// List of frames.
    QVector<Frame*> frames_;

    /// Index of current frame.
    int currentFrame_ = 0;

    /// how fast the frames should be displayed after each other.
    QTimer* animTimer_ = nullptr;
    /// bool check if preview animation is playing.
    bool playing_= false;
    /// how fast the frames should be displayed (Frames per second).
    int fps_ = 10;

    /// label for previewed frames to be displayed.
    QLabel* previewLabel_;

    /// current index of previewed frame.
    int previewIndex_ = 0;

    bool bucketActive_ = false;
    bool replaceActive_ = false;

    /// Checks to see if onion-skin feature is active.
    bool onionSkinOn_ = false;
};
#endif // MAINWINDOW_H
