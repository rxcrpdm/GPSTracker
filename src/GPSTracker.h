#ifndef GPSTRACKER_H
#define GPSTRACKER_H
#include <QObject>
#include <QSerialPort>
#include "KalmanFilter.h"


class GPSTracker : public QObject 
{
    Q_OBJECT
    
    
public:
    explicit GPSTracker(QObject* parent=nullptr);
    bool openPort(const QString& portName, int baud = 9600);
    
    
signals:
    void newFilteredPosition(double lat, double lon);
    void newPosition(double lat, double lon, QString timestamp);
    
    
private slots:
    void onReadyRead();
    
    
private:
    QSerialPort serial;
    QString buffer;
    KalmanFilter kf;
    void parseNMEA(const QString& line);
    double convertNMEACoord(const QString& value, const QString& direction);
};


#endif
