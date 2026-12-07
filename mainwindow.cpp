#include "mainwindow.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QVBoxLayout>

namespace terrarium {

MainWindow::MainWindow()
    : source_(std::make_unique<NormalSensor>()),
      sourcePicker_(new QComboBox(this)),
      temperature_(new QLabel(tr("—"), this)),
      humidity_(new QLabel(tr("—"), this)),
      status_(new QLabel(tr("Klik op Meet om te beginnen"), this))
{
    setWindowTitle(tr("Terrarium Monitor"));
    resize(420, 200);

    sourcePicker_->addItem(tr("Normaal"));
    sourcePicker_->addItem(tr("Te warm"));
    auto* measureButton = new QPushButton(tr("Meet"), this);

    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout;
    form->addRow(tr("Simulatiescenario"), sourcePicker_);
    form->addRow(tr("Temperatuur"), temperature_);
    form->addRow(tr("Luchtvochtigheid"), humidity_);
    form->addRow(tr("Status"), status_);
    layout->addLayout(form);
    layout->addWidget(measureButton);

    connect(sourcePicker_, &QComboBox::currentIndexChanged,
            this, &MainWindow::selectSource);
    connect(measureButton, &QPushButton::clicked,
            this, &MainWindow::takeMeasurement);
}

void MainWindow::selectSource(int index)
{
    if (index == 0) {
        source_ = std::make_unique<NormalSensor>();
    } else {
        source_ = std::make_unique<WarmSensor>();
    }
}

void MainWindow::takeMeasurement()
{
    // Vereiste 5: 5. useful and correct polymorphism (explain why)
    // Dezelfde read()-aanroep via SensorSource leest 25 °C of 31 °C,
    // afhankelijk van welk concreet object de gebruiker selecteerde.
    terrarium_.record(source_->read());
    const Measurement& measurement = terrarium_.latest().value();
    const QLocale locale;
    temperature_->setText(tr("%1 °C").arg(locale.toString(measurement.temperature, 'f', 1)));
    humidity_->setText(tr("%1%").arg(locale.toString(measurement.humidity, 'f', 1)));

    const bool tooWarm = terrarium_.isTooWarm();
    status_->setText(tooWarm ? tr("Temperatuur te hoog") : tr("Temperatuur binnen grens"));
    status_->setStyleSheet(tooWarm ? "color: #b91c1c; font-weight: bold"
                                   : "color: #15803d; font-weight: bold");
}

}
