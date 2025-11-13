/// ----------------------------------------------------------------------------------------------------------------
/// @author     Chris Ventura, Moon Jang, Noah Miller, Damion Barney (Team: Byte Me)
/// @version    11/12/2025 CS3505
/// Repo: https://github.com/University-of-Utah-CS3505/a5-sprite-editor-f25-c7Ventura
///
/// Code Style Reviewed by: Damion Barney
/// ----------------------------------------------------------------------------------------------------------------
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QFileDialog>
#include <QListWidget>
#include "MainWindow.h"
#include "canvasView.h"
#include "spriteDocument.h"
#include "animationPlayer.h"
#include "ui_Mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    doc_ = new SpriteDocument(this);
    doc_->newCanvas(32, 32);

    setupCanvasIntoHost();
    setupZoomControls();
    setupColorPicker();
    setupFrameControls();
    setupBucketReplaceTool();
    setupPreviewAnimation();
    setupSaveLoad();
    setupOnionSkin();

    /// Apply initial FPS setting
    applyFps(doc_->fps());
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupCanvasIntoHost() {
    QWidget *host = ui->canvasHost;

    canvas_ = new CanvasView(host);
    host->layout()->addWidget(canvas_);

    canvas_->setFrame(doc_->currentFrame());
    canvas_->setZoom(zoom_);
    canvas_->setDrawColor(color_);
    canvas_->setMode(CanvasView::Draw);

    refreshFrameListUI();
    if (ui->frameList->count() > 0){
        ui->frameList->setCurrentRow(doc_->currentFrameIndex());
    }
}

void MainWindow::setupZoomControls() {
    /// Connect zoom in and zoom out buttons to their respective slots
    connect(ui->zoomIn, &QToolButton::clicked, this, &MainWindow::zoomIn);
    connect(ui->zoomOut, &QToolButton::clicked, this, &MainWindow::zoomOut);
}

void MainWindow::applyZoom(int z) {
    if (z < 2) z = 2;
    if (z > 64) z = 64;
    zoom_ = z;
    canvas_->setZoom(zoom_);
}

void MainWindow::setupColorPicker() {
    /// Create colorDialog
    auto* colorDialog = new QColorDialog(this);
    colorDialog->setOption(QColorDialog::NoButtons);
    colorDialog->setWindowFlags(Qt::Widget);
    /// Assign colorDialog to replace UI widget
    if (!ui->colorBox->layout()) {
        auto* layout = new QVBoxLayout(ui->colorBox);
        ui->colorBox->setLayout(layout);
    }
    ui->colorBox->layout()->addWidget(colorDialog);

    /// Apply selected drawing color
    connect(colorDialog, &QColorDialog::currentColorChanged, this, [this](const QColor &c)
            {
                if(canvas_){
                    canvas_->setDrawColor(const_cast<QColor&>(c));
                } });
}

void MainWindow::setupFrameControls() {
    /// Connect frame control buttons to their respective slots
    connect(ui->addFrameButton,    &QPushButton::clicked, this, [this]{ doc_->addFrame(); });
    connect(ui->removeFrameButton, &QPushButton::clicked, this, [this]{
        const int row = ui->frameList->currentRow();
        doc_->removeFrame(row);
    });
    connect(ui->frameList, &QListWidget::currentRowChanged, this, &MainWindow::selectFrameList);
    connect(ui->applyCanvasButton, &QPushButton::clicked,
            this, &MainWindow::applyCanvasButtonClicked);

    /// Update frame list UI when frames change
    connect(doc_, &SpriteDocument::frameListChanged, this, &MainWindow::refreshFrameListUI);

    /// Update canvas when current frame changes
    connect(doc_, &SpriteDocument::currentFrameChanged, this, [this](int idx){
        if (canvas_) {
            canvas_->setFrame(doc_->currentFrame());
            if (onionSkinOn_ && idx > 0){
                canvas_->setOnionFrame(doc_->frameAt(idx - 1));
        }
            else {
                canvas_->setOnionFrame(nullptr);
            }
            canvas_->update();
        }
        if (ui->frameList && idx >= 0 && idx < ui->frameList->count()){
            ui->frameList->setCurrentRow(idx);
        }
    });

    player_ = new AnimationPlayer(doc_, this);
    /// Update preview label when new frame pixmap is ready
    connect(player_, &AnimationPlayer::framePixmapReady, this, [this](const QPixmap& pm){
        if (!previewLabel_) return;
        const QPixmap scaled = pm.scaled(previewLabel_->size(),
                                         Qt::KeepAspectRatio,
                                         Qt::FastTransformation);
        previewLabel_->setPixmap(scaled);
    });
}

void MainWindow::setupBucketReplaceTool() {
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

void MainWindow::setupPreviewAnimation() {
    /// previewFrame does not have a layout
    if (!ui->previewFrame->layout()){
        auto *lay = new QVBoxLayout(ui->previewFrame);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->setSpacing(0);
    }
    /// set up and adjust label to hold previewed frames
    previewLabel_ = new QLabel(ui->previewFrame);
    previewLabel_->setAlignment(Qt::AlignCenter);
    previewLabel_->setStyleSheet("background-color: white;");
    ui->previewFrame->layout()->addWidget(previewLabel_);

    connect(ui->PreviewFrame, &QPushButton::clicked, this, &MainWindow::previewClicked);

    /// adjust settings on FPS range and settings
    ui->fpsSlider->setRange(1, 30);
    ui->fpsSlider->setValue(doc_->fps());
    ui->fpsValueLabel->setText(QString::number(ui->fpsSlider->value()) + " FPS");
    connect(ui->fpsSlider, &QSlider::valueChanged, this, &MainWindow::fpsChanged);
    connect(ui->fpsSlider, &QSlider::valueChanged, this, [this](int v){
        ui->fpsValueLabel->setText(QString::number(v) + " FPS");
    });
}

void MainWindow::applyFps(int fps) {
    if (fps < 1) fps = 1;
    if (fps > 60) fps = 60;
    if (player_) player_->setFps(fps);
}

void MainWindow::startPreview() {
    if (playing_) return;
    playing_ = true;
    if (player_) player_->start();
    ui->PreviewFrame->setText("Pause");
}

void MainWindow::stopPreview() {
    if (!playing_) return;
    playing_ = false;
    if (player_) player_->stop();
    ui->PreviewFrame->setText("Preview");
}

void MainWindow::setupSaveLoad() {
    connect(ui->saveButton, &QPushButton::clicked, this, [this]{
        const QString fileName = QFileDialog::getSaveFileName(this, "Save Sprite Project", "", "Sprite JSON (*.json)");
        if (!fileName.isEmpty()) doc_->saveToJson(fileName);
    });

    connect(ui->loadButton, &QPushButton::clicked, this, [this]{
        const QString fileName = QFileDialog::getOpenFileName(this, "Load Sprite Project", "", "Sprite JSON (*.json)");
        if (!fileName.isEmpty()) {
            if (doc_->loadFromJson(fileName)) {
                refreshFrameListUI();
            }
        }
    });
}

void MainWindow::setupOnionSkin() {
    connect(ui->onionSkinButton, &QPushButton::clicked, this, [this]{ onionSkin(); });
}


void MainWindow::onionSkin() {
    onionSkinOn_ = !onionSkinOn_;

    /// Set view of Onion Skin to represent active/inactive
    ui->onionSkinButton->setStyleSheet(onionSkinOn_ ? "background-color: lightgray;" : "");

    if (canvas_) canvas_->setOnionSkin(onionSkinOn_);

    const int idx = doc_->currentFrameIndex();
    if (onionSkinOn_ && idx > 0 && canvas_) {
        canvas_->setOnionFrame(doc_->frameAt(idx - 1));
    } else if (canvas_) {
        canvas_->setOnionFrame(nullptr);
    }
    if (canvas_) canvas_->update();
}

void MainWindow::refreshFrameListUI() {
    if (!ui->frameList) return;

    /// Rebuild frame list UI
    ui->frameList->clear();
    const int n = doc_->frameCount();

    /// Add each frame to the list
    for (int i = 0; i < n; ++i)
        ui->frameList->addItem(QString("Frame %1").arg(i + 1));

    const int idx = doc_->currentFrameIndex();
    if (idx >= 0 && idx < ui->frameList->count()){
        ui->frameList->setCurrentRow(idx);
    }
}

void MainWindow::zoomIn() {
    applyZoom(zoom_ + 2);
}

void MainWindow::zoomOut() {
    applyZoom(zoom_ - 2);
}

void MainWindow::applyCanvasButtonClicked() {
    /// Create new canvas with specified width and height
    const int w = ui->spinCanvasW->value();
    const int h = ui->spinCanvasH->value();
    doc_->newCanvas(w, h);
}

void MainWindow::previewClicked() {
    if (playing_){
        stopPreview();
    } else {
        startPreview();
    }
}

void MainWindow::fpsChanged(int v) {
    applyFps(v);
}

void MainWindow::selectFrameList(int row) {
    doc_->selectFrame(row);
}

