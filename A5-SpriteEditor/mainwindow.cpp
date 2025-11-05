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

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setupCanvasIntoHost();
    setupZoomControls();
    setupColorPicker();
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

void MainWindow::newCanvas(int w, int h)
{
    if (frame_) {
        delete frame_;
        frame_ = nullptr;
    }

    frame_ = new Frame(w, h);
    canvas_->setFrame(frame_);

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
