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
    void onFpsChanged(int v);

private:
    void setupCanvasIntoHost();
    void setupZoomControls();
    void applyZoom(int z);
    void newCanvas(int w, int h);
    void setupColorPicker();
    void setupFrameControls();
    void addFrame();
    void removeFrame();
    void selectFrameList(int row);
    void setupBucketAndReplaceToolControl();

    void setupPreviewAnimation();
    void startPreview();
    void stopPreview();
    void applyFps(int fps);
    void setupSaveLoad();
    void save();
    void load();
    void setupOnionSkin();
    void onionSkin();


private:
    Ui::MainWindow *ui;

    CanvasView* canvas_;
    Frame* frame_;

    int zoom_ = 20;
    QColor color_ = Qt::black;

    QPushButton* btnZoomIn_;
    QPushButton* btnZoomOut_;

    QColorDialog* colorDialog_ = nullptr;

    QVector<Frame*> frames_;
    int currentFrame = 0;

    QTimer* animTimer_ = nullptr;
    bool playing_= false;
    int fps_ = 10;
    QLabel* previewLabel_;
    int previewIndex_ = 0;

    bool bucketActive_ = false;
    bool replaceActive_ = false;
    bool onionSkinOn = false;
};
#endif // MAINWINDOW_H
