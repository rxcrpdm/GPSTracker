# GPS Tracker

A Qt desktop application that reads live position data from a serial GPS receiver, smooths it with a Kalman filter, and displays it in a window alongside an interactive map.

## Overview

GPS Tracker connects to a GPS module over a serial port (USB or UART), parses the incoming NMEA 0183 sentences, and shows the current latitude, longitude, and UTC time in a Qt Widgets window. The position is also sent to an embedded QtLocation/QML map so you can watch the device move in real time.

Raw GPS fixes are noisy, so the project includes a small Kalman filter (built on [Eigen](https://eigen.tuxfamily.org/)) that estimates a smoothed position and velocity from the raw readings.

## Features

- **Serial GPS input** using `QSerialPort` (default 9600 baud)
- **NMEA parsing** of `$GPGGA` and `$GPRMC` sentences, including conversion from `ddmm.mmmm` format to signed decimal degrees
- **Kalman filtering** with a 4-state constant-velocity model `[lat, lon, v_lat, v_lon]`
- **Live UI** with latitude, longitude, and time labels
- **Embedded map** rendered through `QQuickWidget` and a QML file (`map.qml`)
- **Signal/slot architecture** that separates data acquisition from the GUI

## Project Structure

| File | Purpose |
|------|---------|
| `main.cpp` | Application entry point; creates and shows the main window |
| `GPSWindow.h / .cpp` | Main window (`QMainWindow`): labels, map view, and position updates |
| `GPSTracker.h / .cpp` | Opens the serial port, buffers data, parses NMEA sentences, emits position signals |
| `KalmanFilter.h / .cpp` | Linear Kalman filter for smoothing latitude/longitude |
| `map.qml` | QML map component loaded by the window (must expose an `updatePosition(lat, lon)` function) |

## How It Works

```
GPS receiver ──serial──▶ GPSTracker ──signals──▶ GPSWindow ──▶ Labels + QML map
                           │
                           └──▶ KalmanFilter (smoothed lat/lon)
```

1. `GPSTracker` reads bytes from the serial port and accumulates them until a full line is available.
2. Each line is parsed. `$GPGGA` and `$GPRMC` sentences yield latitude, longitude, and a timestamp.
3. For `$GPGGA` fixes, the coordinates are passed through the Kalman filter (predict, then update).
4. `GPSTracker` emits two signals:
   - `newPosition(lat, lon, timestamp)` carries the raw reading
   - `newFilteredPosition(lat, lon)` carries the Kalman-smoothed reading
5. `GPSWindow` receives `newPosition`, updates the labels, and calls the QML `updatePosition` function to move the map.

## Requirements

- **C++11** or newer compiler
- **Qt 5 or 6** with the following modules:
  - Widgets
  - SerialPort
  - Quick / QuickWidgets
  - Location (for the map)
- **Eigen 3** (header-only)
- A GPS receiver that outputs NMEA 0183 sentences over a serial connection

## Building

Add the required modules and Eigen include path to your build configuration. For example, with qmake:

```qmake
QT += widgets serialport quickwidgets location

INCLUDEPATH += /path/to/eigen3

SOURCES += main.cpp GPSWindow.cpp GPSTracker.cpp KalmanFilter.cpp
HEADERS += GPSWindow.h GPSTracker.h KalmanFilter.h
```

Then build with your usual Qt workflow (Qt Creator, or `qmake && make`).

## Configuration

The serial port is currently set in the `GPSWindow` constructor:

```cpp
tracker.openPort("COM3", 9600); // Linux: "/dev/ttyUSB0"
```

Change the port name and baud rate to match your hardware. Make sure `map.qml` is available in the application's working directory at runtime.

## Usage

1. Connect your GPS receiver and note its port (e.g. `COM3` on Windows, `/dev/ttyUSB0` on Linux).
2. Update the port name in `GPSWindow.cpp` if needed.
3. Build and run the application.
4. Once the receiver has a fix, the latitude, longitude, and time labels update and the map follows the position.

## Tuning the Kalman Filter

The filter's behavior is controlled by the matrices set in the `KalmanFilter` constructor:

- `R` (measurement noise, default `5e-6`): increase for heavier smoothing, decrease to trust GPS readings more
- `Q` (process noise, default `1e-7`): increase to react faster to real movement
- `P` (initial uncertainty, default `10`)

## Known Limitations

- Only `$GPGGA` and `$GPRMC` sentences are handled; other talkers (e.g. `$GNGGA`) are ignored.
- The serial port and baud rate are hard-coded.
- The Kalman-smoothed position (`newFilteredPosition`) is emitted but not yet displayed in the UI.
- Fixes with empty coordinate fields are converted to `0.0`, and no checksum validation is performed.

