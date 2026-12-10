#ifndef VISION_STATION_MAIN_WINDOW_H
#define VISION_STATION_MAIN_WINDOW_H

#include <QMainWindow>
#include <opencv2/core.hpp>

class QLabel;
class QSlider;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onThresholdChanged(int value);

private:
    void updateDisplay(int threshold);

    QLabel* m_imageLabel = nullptr;
    QLabel* m_thresholdLabel = nullptr;
    QSlider* m_thresholdSlider = nullptr;
    cv::Mat m_sourceImage;
};

#endif
