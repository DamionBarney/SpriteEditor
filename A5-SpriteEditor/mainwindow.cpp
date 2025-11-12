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
#include <QTimer>
#include <QPixmap>
#include <QLabel>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QBuffer>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupCanvasIntoHost();
    setupZoomControls();
    setupColorPicker();
    setupFrameControls();
    setupBucketAndReplaceToolControl();
    setupPreviewAnimation();
    setupSaveLoad();
    setupOnionSkin();
}

MainWindow::~MainWindow()
{
    delete frame_;
    delete ui;
}

void MainWindow::setupCanvasIntoHost()
{
    QWidget *host = ui->canvasHost;

    canvas_ = new CanvasView(host);
    host->layout()->addWidget(canvas_);

    frame_ = new Frame(32, 32);
    canvas_->setFrame(frame_);
    canvas_->setZoom(zoom_);
    QColor c = color_;
    canvas_->setDrawColor(c);
    canvas_->setMode(CanvasView::Draw);
    frames_.append(frame_);
    currentFrame_ = 0;

    ui->frameList->addItem("Frame 1");
    ui->frameList->setCurrentRow(0);
}

void MainWindow::setupZoomControls()
{
    /// Connect zoom in and zoom out buttons to their respective slots
    connect(ui->zoomIn, &QToolButton::clicked, this, &MainWindow::onZoomIn);
    connect(ui->zoomOut, &QToolButton::clicked, this, &MainWindow::onZoomOut);
}

void MainWindow::applyZoom(int z)
{
    /// Clamp zoom level between 2 and 64
    z = std::clamp(z, 2, 64);

    zoom_ = z;
    canvas_->setZoom(zoom_);
}

void MainWindow::setupFrameControls()
{
    /// Connect frame control buttons to their respective slots
    connect(ui->addFrameButton, &QPushButton::clicked, this, &MainWindow::addFrame);
    connect(ui->removeFrameButton, &QPushButton::clicked, this, &MainWindow::removeFrame);
    connect(ui->frameList, &QListWidget::currentRowChanged, this, &MainWindow::selectFrameList);
}

void MainWindow::setupBucketAndReplaceToolControl()
{
    /// Connect fill bucket button to set canvas mode to Bucket
    connect(ui->fillBucketButton, &QPushButton::clicked, this, [this]()
            {
        if(canvas_){
            /// Toggle bucket mode on and off
            if(canvas_->getMode() != CanvasView::Bucket){
                canvas_->setMode(CanvasView::Bucket);
                ui->fillBucketButton->setStyleSheet("background-color: lightgray;");
                ui->colorReplacerButton->setStyleSheet("");
            }
            else {
                canvas_->setMode(CanvasView::Draw);
                ui->fillBucketButton->setStyleSheet("");
            }
        } });

    /// Connect color replacer button to set canvas mode to Replace
    connect(ui->colorReplacerButton, &QPushButton::clicked, this, [this]()
            {
        if(canvas_){
            /// Toggle replace mode on and off
            if(canvas_->getMode() != CanvasView::Replace){
                canvas_->setMode(CanvasView::Replace);
                ui->colorReplacerButton->setStyleSheet("background-color: lightgray;");
                ui->fillBucketButton->setStyleSheet("");
            }
            else{
                canvas_->setMode(CanvasView::Draw);
                ui->colorReplacerButton->setStyleSheet("");
            }
        } });
}

void MainWindow::newCanvas(int w, int h)
{
    Frame *fresh = new Frame(w, h);

    /// Replace current frame with new frame, adjusting frame list as necessary
    if (currentFrame_ < 0 || currentFrame_ >= frames_.size())
    {
        qDeleteAll(frames_);
        frames_.clear();
        ui->frameList->clear();

        frames_.append(fresh);
        ui->frameList->addItem("Frame 1");
        currentFrame_ = 0;
        ui->frameList->setCurrentRow(0);
    }
    /// Replace existing frame at current index
    else
    {
        Frame *old = frames_[currentFrame_];
        frames_[currentFrame_] = fresh;
        if (old == frame_)
        {
            delete old;
        }
        else
        {
            delete old;
        }
    }

    frame_ = fresh;
    canvas_->setFrame(frame_);
    canvas_->updateGeometry();
    canvas_->update();

    /// Update canvas size spin boxes
    if (ui->spinCanvasW)
        ui->spinCanvasW->setValue(w);
    if (ui->spinCanvasH)
        ui->spinCanvasH->setValue(h);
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
    /// Create new canvas with specified width and height
    const int w = ui->spinCanvasW->value();
    const int h = ui->spinCanvasH->value();
    newCanvas(w, h);
}

void MainWindow::setupColorPicker()
{
    /// Create colorDialog
    colorDialog_ = new QColorDialog(this);
    colorDialog_->setOption(QColorDialog::NoButtons);
    colorDialog_->setWindowFlags(Qt::Widget);
    /// Assign colorDialog to replace UI widget
    if (ui->colorBox->layout() == nullptr)
    {
        QVBoxLayout *layout = new QVBoxLayout(ui->colorBox);
        ui->colorBox->setLayout(layout);
    }
    ui->colorBox->layout()->addWidget(colorDialog_);

    /// Apply selected drawing color
    connect(colorDialog_, &QColorDialog::currentColorChanged, this, [this](const QColor &color)
            {
        if(canvas_){
            canvas_->setDrawColor(const_cast<QColor&>(color));
        } });
}

void MainWindow::addFrame()
{
    /// Create new frame with same width and height
    int width = frame_->getWidth();
    int height = frame_->getHeight();
    Frame *newFrame = new Frame(width, height);
    frames_.append(newFrame);

    /// Add frame to ui
    ui->frameList->addItem(QString("Frame %1").arg(frames_.size()));
    ui->frameList->setCurrentRow(frames_.size() - 1);

    /// Display new frame
    currentFrame_ = frames_.size() - 1;
    frame_ = frames_[currentFrame_];
    canvas_->setFrame(frame_);
    canvas_->update();
}

void MainWindow::removeFrame()
{
    int frameIndex = ui->frameList->currentRow();

    /// Validate frame index
    if (frameIndex < 0 || frameIndex >= frames_.size())
    {
        return;
    }

    /// Clear frame if only 1 frame exists
    if (frames_.size() == 1)
    {
        QColor transparent = Qt::transparent;
        frames_[0]->clear(transparent);
        canvas_->update();
        return;
    }

    /// Remove current frame
    delete frames_[frameIndex];
    frames_.removeAt(frameIndex);
    delete ui->frameList->takeItem(frameIndex);

    /// Update frame index to previous frame
    if (frameIndex >= frames_.size())
    {
        frameIndex = frames_.size() - 1;
    }

    /// Update all frames index
    for (int i = 0; i < ui->frameList->count(); ++i)
        ui->frameList->item(i)->setText(QString("Frame %1").arg(i + 1));

    /// Display previous frame
    currentFrame_ = frameIndex;
    frame_ = frames_[currentFrame_];
    canvas_->setFrame(frame_);
    canvas_->update();
    ui->frameList->setCurrentRow(currentFrame_);
}

void MainWindow::selectFrameList(int row)
{
    if (row < 0 || row >= frames_.size())
        return;
    /// Set canvas and frame to selected frame
    currentFrame_ = row;
    frame_ = frames_[row];
    canvas_->setFrame(frame_);

    /// Re-apply onion skin to selected frame if active
    if (onionSkinOn_ && row > 0)
    {
        canvas_->setOnionFrame(frames_[row - 1]);
    }
    else
    {
        canvas_->setOnionFrame(nullptr);
    }

    canvas_->update();
}

void MainWindow::setupPreviewAnimation()
{
    /// previewFrame does not have a layout
    if (!ui->previewFrame->layout())
    {
        auto *lay = new QVBoxLayout(ui->previewFrame);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->setSpacing(0);
    }
    /// set up and adjust label to hold previewed frames
    previewLabel_ = new QLabel(ui->previewFrame);
    previewLabel_->setAlignment(Qt::AlignCenter);
    previewLabel_->setStyleSheet("background-color: white;");
    ui->previewFrame->layout()->addWidget(previewLabel_);
    /// set up timer for FPS adjustment
    animTimer_ = new QTimer(this);
    connect(animTimer_, &QTimer::timeout, this, &MainWindow::onAnimTick);

    connect(ui->PreviewFrame, &QPushButton::clicked, this, &MainWindow::onPreviewClicked);

    /// adjust settings on FPS range and settings
    ui->fpsSlider->setRange(1, 30);
    ui->fpsSlider->setValue(fps_);
    connect(ui->fpsSlider, &QSlider::valueChanged, this, &MainWindow::onFpsChanged);
    applyFps(fps_);
}

void MainWindow::applyFps(int fps)
{
    /// apply changed FPS
    fps_ = std::max(1, std::min(60, fps));
    animTimer_->setInterval(1000 / fps_);
}

void MainWindow::startPreview()
{
    if (playing_ || frames_.isEmpty())
        return;
    int start = ui->frameList->currentRow();
    previewIndex_ = (start >= 0 && start < frames_.size()) ? start : 0;
    /// preview label must be present before displayed frames is attempted
    if (previewLabel_)
    {
        const QImage &img = frames_[previewIndex_]->image();
        const QPixmap pm = QPixmap::fromImage(img)
                               .scaled(previewLabel_->size(),
                                       Qt::KeepAspectRatio,
                                       Qt::FastTransformation);
        previewLabel_->setPixmap(pm);
    }

    /// update button text while preview is active
    playing_ = true;
    animTimer_->start();
    ui->PreviewFrame->setText("Pause");
}

void MainWindow::stopPreview()
{
    if (!playing_)
        return;
    /// preview is not active, update preview button text and stop playing preview
    playing_ = false;
    animTimer_->stop();
    ui->PreviewFrame->setText("Preview");
}

void MainWindow::onPreviewClicked()
{
    if (playing_)
        stopPreview();
    else
        startPreview();
}

void MainWindow::onAnimTick()
{
    if (!playing_ || frames_.isEmpty())
    {
        stopPreview();
        return;
    }

    previewIndex_ = (previewIndex_ + 1) % frames_.size();
    /// preview label must be present before any frames can be displayed for previewing frames
    if (previewLabel_)
    {
        const QImage &img = frames_[previewIndex_]->image();
        const QPixmap pm = QPixmap::fromImage(img)
                               .scaled(previewLabel_->size(),
                                       Qt::KeepAspectRatio,
                                       Qt::FastTransformation);
        previewLabel_->setPixmap(pm);
    }
}

void MainWindow::onFpsChanged(int v)
{
    const bool wasPlaying = playing_;

    /// if preview was playing, stop it to apply new FPS
    if (wasPlaying)
        animTimer_->stop();
    applyFps(v);

    /// resume preview if it was playing before FPS change
    if (wasPlaying)
        animTimer_->start();
}

void MainWindow::setupSaveLoad()
{
    connect(ui->saveButton, &QPushButton::clicked, this, &MainWindow::save);
    connect(ui->loadButton, &QPushButton::clicked, this, &MainWindow::load);
}

void MainWindow::save()
{
    /// Open File Dialog to select save location
    QString fileName = QFileDialog::getSaveFileName(this, "Save Sprite Project", "", "Sprite JSON (*.json)");
    if (fileName.isEmpty())
        return;

    /// Build json data from Frame settings
    QJsonObject root;
    root["width"] = frame_->getWidth();
    root["height"] = frame_->getHeight();
    root["fps"] = fps_;

    /// Convert each frame into array of pixels
    QJsonArray frameArray;
    for (int i = 0; i < frames_.size(); ++i)
    {
        Frame *f = frames_[i];
        QByteArray arr;
        QBuffer buffer(&arr);
        buffer.open(QIODevice::WriteOnly);
        f->image().save(&buffer, "PNG");
        /// Converts pixel data to string
        frameArray.append(QString::fromLatin1(arr.toBase64()));
    }
    /// Save json to file
    root["frames"] = frameArray;
    QJsonDocument doc(root);
    QFile file(fileName);
    file.open(QIODevice::WriteOnly);
    file.write(doc.toJson());
}

void MainWindow::load()
{
    /// Open file dialog to select file
    QString fileName = QFileDialog::getOpenFileName(this, "Load Sprite Project", "", "Sprite JSON (*.json)");
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    file.open(QIODevice::ReadOnly);

    /// Get data from Json file
    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject())
        return;

    /// Set sprite settings from Json
    QJsonObject root = doc.object();
    int width = root["width"].toInt(32);
    int height = root["height"].toInt(32);
    fps_ = root["fps"].toInt(32);
    applyFps(fps_);

    /// Clear out any pre-existing frames
    qDeleteAll(frames_);
    frames_.clear();
    ui->frameList->clear();

    /// Build each frame from Json data
    QJsonArray frameArr = root["frames"].toArray();
    for (int i = 0; i < frameArr.size(); ++i)
    {
        QByteArray ba = QByteArray::fromBase64(frameArr[i].toString().toLatin1());
        QImage img;
        img.loadFromData(ba, "PNG");

        Frame *f = new Frame(width, height);
        f->image() = img;
        frames_.append(f);
        ui->frameList->addItem(QString("Frame %1").arg(i + 1));
    }

    /// Set view to first frame
    currentFrame_ = 0;
    frame_ = frames_.first();
    ui->frameList->setCurrentRow(0);
    canvas_->update();
}

void MainWindow::setupOnionSkin()
{
    connect(ui->onionSkinButton, &QPushButton::clicked, this, &MainWindow::onionSkin);
}

void MainWindow::onionSkin()
{
    onionSkinOn_ = !onionSkinOn_;

    /// Set view of Onion Skin to represent active/inactive
    if (onionSkinOn_)
    {
        ui->onionSkinButton->setStyleSheet("background-color: lightgray;");
    }
    else
    {
        ui->onionSkinButton->setStyleSheet("");
    }

    canvas_->setOnionSkin(onionSkinOn_);

    /// Retrieve previous frame for onion skin
    if (onionSkinOn_ && currentFrame_ > 0)
    {
        canvas_->setOnionFrame(frames_[currentFrame_ - 1]);
    }
    else
    {
        canvas_->setOnionFrame(nullptr);
    }
    canvas_->update();
}
