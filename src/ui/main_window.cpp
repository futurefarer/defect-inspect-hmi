#include "ui/main_window.h"
#include "ui/image_converter.h"


#include <QLabel>
#include <QPixmap>
#include <QString>
#include <opencv2/imgproc.hpp>
#include "vision/synthetic_image.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Vision Station - M1a"));
    resize(800, 600);

    m_imageLabel = new QLabel(this);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    setCentralWidget(m_imageLabel);

    showGeneratedImage();
}

void MainWindow::showGeneratedImage() {
    cv::Mat image = makeSyntheticImage();
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    cv::Mat binary;
    cv::threshold(gray, binary, 128.0, 255.0, cv::THRESH_BINARY_INV);

    m_imageLabel->setPixmap(QPixmap::fromImage(matToQImage(binary)));
}