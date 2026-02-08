#include "gpswindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QDebug>


GPSWindow::GPSWindow(QWidget* parent): QMainWindow(parent) 
{
    QWidget* center = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout();


    latLabel = new QLabel("Latitude: ");
    lonLabel = new QLabel("Longitude: ");
    timeLabel = new QLabel("Time: ");


    layout->addWidget(latLabel);
    layout->addWidget(lonLabel);
    layout->addWidget(timeLabel);


    // Map widget using QtLocation + QML
    mapView = new QQuickWidget();
    mapView->setResizeMode(QQuickWidget::SizeRootObjectToView);
    mapView->setSource(QUrl::fromLocalFile("map.qml"));
    layout->addWidget(mapView, 1);


    center->setLayout(layout);
    setCentralWidget(center);


    connect(&tracker, &GPSTracker::newPosition, this, &GPSWindow::updatePosition);


    tracker.openPort("COM3", 9600); // change for Linux: "/dev/ttyUSB0"
}


void GPSWindow::updatePosition(double lat, double lon, QString t) 
{
    latLabel->setText("Latitude: " + QString::number(lat, 'f', 6));
    lonLabel->setText("Longitude: " + QString::number(lon, 'f', 6));
    timeLabel->setText("Time: " + t);


    // Update map center
    QObject* root = mapView->rootObject();
    if (root) 
    {
        QMetaObject::invokeMethod(root, "updatePosition",
        Q_ARG(QVariant, lat), Q_ARG(QVariant, lon));
    }
    (double lat, double lon, QString t) 
    {
        latLabel->setText("Latitude: " + QString::number(lat, 'f', 6));
        lonLabel->setText("Longitude: " + QString::number(lon, 'f', 6));
        timeLabel->setText("Time: " + t);
    
    }
}
