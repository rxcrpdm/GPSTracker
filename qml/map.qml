import QtQuick 2.15
import QtQuick.Controls 2.15
import QtLocation 5.15
import QtPositioning 5.15

Item {
    width: 600
    height: 400

    Plugin {
        id: osmPlugin
        name: "osm"
    }

    Map {
        id: map
        anchors.fill: parent
        plugin: osmPlugin
        center: QtPositioning.coordinate(0, 0)
        zoomLevel: 16

        MapQuickItem {
            id: marker
            anchorPoint.x: image.width / 2
            anchorPoint.y: image.height
            coordinate: QtPositioning.coordinate(0, 0)
            sourceItem: Image {
                id: image
                source: "qrc:/marker.png"   // Or use any PNG icon
                width: 32
                height: 32
            }
        }

        function updatePosition(lat, lon) {
            var coord = QtPositioning.coordinate(lat, lon)
            map.center = coord
            marker.coordinate = coord
        }
    }
}

