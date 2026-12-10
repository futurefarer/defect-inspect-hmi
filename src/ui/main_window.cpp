#include "ui/main_window.h"
#include "ui/image_converter.h"


#include <QLabel>
#include <QPixmap>
#include <QString>
#include <opencv2/imgproc.hpp>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Vision Station - M1a"));
    resize(800, 600);

    m_imageLabel = new QLabel(this);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    setCentralWidget(m_imageLabel);

    showGeneratedImage();
}

void MainWindow::showGeneratedImage() {
    cv::Mat image(480, 640, CV_8UC3, cv::Scalar(235, 235, 235));
    cv::circle(image, cv::Point(160, 160), 40, cv::Scalar(30, 30, 30), cv::FILLED);
    cv::circle(image, cv::Point(360, 220), 25, cv::Scalar(30, 30, 30), cv::FILLED);
    cv::rectangle(image, cv::Rect(420, 300, 120, 80), cv::Scalar(30, 30, 30), cv::FILLED);
    cv::rectangle(image, cv::Rect(80, 340, 100, 60), cv::Scalar(200, 200, 200), cv::FILLED);

    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    cv::Mat binary;
    cv::threshold(gray, binary, 128.0, 255.0, cv::THRESH_BINARY_INV);

    m_imageLabel->setPixmap(QPixmap::fromImage(matToQImage(binary)));
}