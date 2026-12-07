#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "terrarium.h"
#include <QWidget>
#include <memory>

class QComboBox;
class QLabel;

namespace terrarium {

class MainWindow final : public QWidget {
public:
    MainWindow();

private:
    void selectSource(int index);
    void takeMeasurement();

    Terrarium terrarium_;
    std::unique_ptr<SensorSource> source_;
    QComboBox* sourcePicker_;
    QLabel* temperature_;
    QLabel* humidity_;
    QLabel* status_;
};

}
#endif
