#include "ui/main_window.h"
#include "ui/image_converter.h"
#include "vision/synthetic_image.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QSlider>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>
#include <opencv2/imgproc.hpp>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Vision Station - M1b"));
    resize(800, 700);

    m_sourceImage = makeSyntheticImage();

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    m_imageLabel = new QLabel(central);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_imageLabel, 1);

    auto* controls = new QHBoxLayout();
    auto* thresholdText = new QLabel(QStringLiteral("阈值:"), central);

    m_thresholdSlider = new QSlider(Qt::Horizontal, central);
    m_thresholdSlider->setRange(0, 255);
    m_thresholdSlider->setValue(128);

    m_thresholdLabel = new QLabel(QStringLiteral("128"), central);

    controls->addWidget(thresholdText);
    controls->addWidget(m_thresholdSlider, 1);
    controls->addWidget(m_thresholdLabel);
    layout->addLayout(controls);

    setCentralWidget(central);

    connect(m_thresholdSlider, &QSlider::valueChanged,
            this, &MainWindow::onThresholdChanged);

    updateDisplay(m_thresholdSlider->value());
}

void MainWindow::onThresholdChanged(int value) {
    m_thresholdLabel->setText(QString::number(value));
    updateDisplay(value);
}

void MainWindow::updateDisplay(int threshold) {
    cv::Mat gray;
    cv::cvtColor(m_sourceImage, gray, cv::COLOR_BGR2GRAY);

    cv::Mat binary;
    cv::threshold(gray, binary, threshold, 255.0, cv::THRESH_BINARY_INV);

    m_imageLabel->setPixmap(QPixmap::fromImage(matToQImage(binary)));
}
