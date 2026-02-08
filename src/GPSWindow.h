#include <QQuickWidget>
#ifndef GPSWINDOW_H
#define GPSWINDOW_H
#include <QMainWindow>
#include "gpstracker.h"


class QLabel;


class GPSWindow : public QMainWindow 
{
    Q_OBJECT
public:
    explicit GPSWindow(QWidget* parent=nullptr);
    
    
private:
    GPSTracker tracker;
    QLabel* latLabel;
    QLabel* lonLabel;
    QLabel* timeLabel;
    QQuickWidget* mapView;
    Q_OBJECT
public:
    explicit GPSWindow(QWidget* parent=nullptr);
    
    
private:
    GPSTracker tracker;
    QLabel* latLabel;
    QLabel* lonLabel;
    QLabel* timeLabel;
    
    
private slots:
    void updatePosition(double lat, double lon, QString time);
};


#endif
