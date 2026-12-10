#ifndef VISION_STATION_MAIN_WINDOW_H
#define VISION_STATION_MAIN_WINDOW_H

#include <QMainWindow>

class QLabel;
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void showGeneratedImage();

    QLabel* m_imageLabel = nullptr;
};

#endif