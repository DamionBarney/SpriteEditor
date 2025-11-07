#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "canvasView.h"
#include "frame.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QStatusBar>
#include <algorithm>
#include <QSpinBox>
#include <QColorDialog>
#include "canvasView.h"
#include <QTimer>
#include <QPixmap>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupCanvasIntoHost();
    setupZoomControls();
    setupColorPicker();
    setupFrameControls();
    setupBucketToolControl();
    setupPreviewAnimation();
}

MainWindow::~MainWindow()
{
    delete frame_;
    delete ui;
}

void MainWindow::setupCanvasIntoHost()
{
    QWidget* host = ui->canvasHost;

    canvas_ = new CanvasView(host);
    host->layout()->addWidget(canvas_);

    frame_ = new Frame(32, 32);
    canvas_->setFrame(frame_);
    canvas_->setZoom(zoom_);
    QColor c = color_;
    canvas_->setDrawColor(c);
    canvas_->setMode(CanvasView::Draw);
    frames_.append(frame_);
    currentFrame = 0;

    ui->frameList->addItem("Frame 1");
    ui->frameList->setCurrentRow(0);
}

void MainWindow::setupZoomControls()
{

    connect(ui->ZoomIn,  &QToolButton::clicked, this, &MainWindow::onZoomIn);
    connect(ui->ZoomOut, &QToolButton::clicked, this, &MainWindow::onZoomOut);
}

void MainWindow::applyZoom(int z)
{
    z = std::clamp(z, 2, 64);

    zoom_ = z;
    canvas_->setZoom(zoom_);
}

void MainWindow::setupFrameControls()
{
    connect(ui->addFrameButton, &QPushButton::clicked, this, &MainWindow::addFrame);
    connect(ui->removeFrameButton, &QPushButton::clicked, this, &MainWindow::removeFrame);
    connect(ui->frameList, &QListWidget::currentRowChanged, this, &MainWindow::selectFrameList);
}

void MainWindow::setupBucketToolControl()
{
    // we might want to make the buttons have diff colors when it is on/off.
    connect(ui->fillBucketButton, &QPushButton::clicked, this, [this](){if(canvas_)
 { if(canvas_->getMode() != CanvasView::Bucket) { canvas_->setMode(CanvasView::Bucket);} else {canvas_->setMode(CanvasView::Draw);}}});

    connect(ui->colorReplacerButton, &QPushButton::clicked, this, [this](){if(canvas_)
 { if(canvas_->getMode() != CanvasView::Replace) { canvas_->setMode(CanvasView::Replace);} else {canvas_->setMode(CanvasView::Draw);}}});
}

void MainWindow::newCanvas(int w, int h)
{
    Frame* fresh = new Frame(w, h);

    if (currentFrame < 0 || currentFrame >= frames_.size()) {
        qDeleteAll(frames_);
        frames_.clear();
        ui->frameList->clear();

        frames_.append(fresh);
        ui->frameList->addItem("Frame 1");
        currentFrame = 0;
        ui->frameList->setCurrentRow(0);
    } else {
        Frame* old = frames_[currentFrame];
        frames_[currentFrame] = fresh;
        if (old == frame_) {
            delete old;
        } else {
            delete old;
        }
    }

    frame_ = fresh;
    canvas_->setFrame(frame_);
    canvas_->updateGeometry();
    canvas_->update();

    if (ui->spinCanvasW) ui->spinCanvasW->setValue(w);
    if (ui->spinCanvasH) ui->spinCanvasH->setValue(h);
}


void MainWindow::onZoomIn()
{
    applyZoom(zoom_ + 2);
}

void MainWindow::onZoomOut()
{
    applyZoom(zoom_ - 2);
}

void MainWindow::on_applyCanvasButton_clicked()
{
    const int w = ui->spinCanvasW->value();
    const int h = ui->spinCanvasH->value();
    newCanvas(w, h);
}

void MainWindow::setupColorPicker(){
    colorDialog_ = new QColorDialog(this);
    colorDialog_->setOption(QColorDialog::NoButtons);
    colorDialog_->setWindowFlags(Qt::Widget);
    if (ui->colorBox->layout() == nullptr){
        QVBoxLayout* layout = new QVBoxLayout(ui->colorBox);
        ui->colorBox->setLayout(layout);
    }
    ui->colorBox->layout()->addWidget(colorDialog_);

    connect(colorDialog_, &QColorDialog::currentColorChanged, this, [this](const QColor &color){
        if(canvas_){
            canvas_->setDrawColor(const_cast<QColor&>(color));
        }
    });
}

void MainWindow::addFrame(){
    int width = frame_->getWidth();
    int height = frame_->getHeight();
    Frame* newFrame = new Frame(width, height);
    frames_.append(newFrame);

    ui->frameList->addItem(QString("Frame %1").arg(frames_.size()));
    ui->frameList->setCurrentRow(frames_.size()-1);

    currentFrame = frames_.size() - 1;
    frame_ = frames_[currentFrame];
    canvas_->setFrame(frame_);
    canvas_->update();

}

void MainWindow::removeFrame(){
    int frameIndex = ui->frameList->currentRow();
    if (frameIndex <= 0 || frameIndex >= frames_.size())
        return;
    if (frames_.size() == 1) return;
    delete frames_[frameIndex];
    frames_.removeAt(frameIndex);
    delete ui->frameList->takeItem(frameIndex);
    if(currentFrame != 0)
        currentFrame -= 1;
    frame_ = frames_[currentFrame];
    canvas_->setFrame(frame_);
    canvas_->update();
    ui->frameList->setCurrentRow(currentFrame);
}

void MainWindow::selectFrameList(int row){
    if (row < 0 || row >= frames_.size()) return;
    currentFrame = row;
    frame_ = frames_[row];
    canvas_->setFrame(frame_);
    canvas_->update();
}

void MainWindow::setupPreviewAnimation(){
    if (!ui->previewFrame->layout()) {
        auto *lay = new QVBoxLayout(ui->previewFrame);
        lay->setContentsMargins(0,0,0,0);
        lay->setSpacing(0);
    }

    previewLabel_ = new QLabel(ui->previewFrame);
    previewLabel_->setAlignment(Qt::AlignCenter);
    previewLabel_->setStyleSheet("background-color: white;");
    ui->previewFrame->layout()->addWidget(previewLabel_);

    animTimer_ = new QTimer(this);
    connect(animTimer_, &QTimer::timeout, this, &MainWindow::onAnimTick);

    connect(ui->PreviewFrame, &QPushButton::clicked, this, &MainWindow::onPreviewClicked);

    ui->fpsSlider->setRange(1, 30);
    ui->fpsSlider->setValue(fps_);
    connect(ui->fpsSlider, &QSlider::valueChanged, this, &MainWindow::onFpsChanged);
    applyFps(fps_);
}

void MainWindow::applyFps(int fps) {
    fps_ = std::max(1, std::min(60, fps));
    animTimer_->setInterval(1000 / fps_);
}

void MainWindow::startPreview() {
    if (playing_ || frames_.isEmpty()) return;

    int start = ui->frameList->currentRow();
    previewIndex_ = (start >= 0 && start < frames_.size()) ? start : 0;

    if (previewLabel_) {
        const QImage &img = frames_[previewIndex_]->image();
        const QPixmap pm = QPixmap::fromImage(img)
                               .scaled(previewLabel_->size(),
                                       Qt::KeepAspectRatio,
                                       Qt::FastTransformation);
        previewLabel_->setPixmap(pm);
    }

    playing_ = true;
    animTimer_->start();
    ui->PreviewFrame->setText("Pause");
}

void MainWindow::stopPreview() {
    if (!playing_) return;
    playing_ = false;
    animTimer_->stop();
    ui->PreviewFrame->setText("Preview");
}

void MainWindow::onPreviewClicked() {
    if (playing_) stopPreview();
    else          startPreview();
}

void MainWindow::onAnimTick() {
    if (!playing_ || frames_.isEmpty()) { stopPreview(); return; }

    previewIndex_ = (previewIndex_ + 1) % frames_.size();

    if (previewLabel_) {
        const QImage &img = frames_[previewIndex_]->image();
        const QPixmap pm = QPixmap::fromImage(img)
                               .scaled(previewLabel_->size(),
                                       Qt::KeepAspectRatio,
                                       Qt::FastTransformation);
        previewLabel_->setPixmap(pm);
    }
}

void MainWindow::onFpsChanged(int v) {
    const bool wasPlaying = playing_;
    if (wasPlaying) animTimer_->stop();
    applyFps(v);
    if (wasPlaying) animTimer_->start();
}
