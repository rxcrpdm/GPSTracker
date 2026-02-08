#include "gpstracker.h"
#include <QStringList>
#include <QDebug>


GPSTracker::GPSTracker(QObject* parent) : QObject(parent) {}


bool GPSTracker::openPort(const QString& portName, int baud) 
{
    serial.setPortName(portName);
    serial.setBaudRate(baud);
    connect(&serial, &QSerialPort::readyRead, this, &GPSTracker::onReadyRead);
    return serial.open(QIODevice::ReadOnly);
}


void GPSTracker::onReadyRead() 
{
    buffer += serial.readAll();
    while (buffer.contains("\n")) 
    {
        int idx = buffer.indexOf("\n");
        QString line = buffer.left(idx).trimmed();
        buffer.remove(0, idx + 1);
        parseNMEA(line);
    }
}


void GPSTracker::parseNMEA(const QString& line) 
{
    if (!line.startsWith("$")) 
    {
        return;
    }
    auto fields = line.split(",");


    if (fields[0] == "$GPGGA" && fields.size() > 5) 
    {
        double lat = convertNMEACoord(fields[2], fields[3]);
        double lon = convertNMEACoord(fields[4], fields[5]);
        kf.predict(1.0);
        kf.update(lat, lon);
        emit newFilteredPosition(kf.lat(), kf.lon());
        emit newPosition(lat, lon, fields[1]);
    }


    if (fields[0] == "$GPRMC" && fields.size() > 9) 
    {
        double lat = convertNMEACoord(fields[3], fields[4]);
        double lon = convertNMEACoord(fields[5], fields[6]);
        emit newPosition(lat, lon, fields[1]);
    }
}


double GPSTracker::convertNMEACoord(const QString& v, const QString& d) 
{
    if (v.isEmpty()) 
    {
        return 0.0;
    }
    double raw = v.toDouble();
    double degrees = int(raw / 100);
    double minutes = raw - degrees * 100;
    double coord = degrees + minutes / 60.0;
    if (d == "S" || d == "W") 
    {
        coord = -coord;
    }
    return coord;
}
