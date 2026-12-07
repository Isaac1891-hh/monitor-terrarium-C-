# Terrarium Monitor

Qt Widgets-app die temperatuur en luchtvochtigheid toont. De tussentijdse
versie heeft twee gesimuleerde meetbronnen en waarschuwt boven 28 °C.

## Vereiste 1: 1. UML diagram of the entire planned project

```mermaid
classDiagram
    QWidget <|-- MainWindow
    MainWindow *-- Terrarium
    MainWindow *-- SensorSource : actieve bron
    Terrarium *-- Measurement : laatste meting
    Terrarium *-- "0..*" Measurement : geplande historie
    SensorSource <|-- NormalSensor
    SensorSource <|-- WarmSensor
    SensorSource <|-- CsvSensor
    SensorSource ..> Measurement : levert
    MainWindow ..> SettingsStore
    SettingsStore ..> Terrarium : laadt grenzen

    class SensorSource {
        <<abstract>>
        +read() Measurement
    }
    class Measurement {
        +double temperature
        +double humidity
    }
    class Terrarium {
        -double maximumTemperature
        +record(Measurement)
        +isTooWarm() bool
    }
    class CsvSensor {
        <<planned>>
    }
    class SettingsStore {
        <<planned>>
    }
```

De geplande eindversie bevat CSV-import, instelbare en opgeslagen grenzen
en een tabel met meetgeschiedenis.

## Bouwen in Qt Creator

1. Installeer Qt 6 Desktop, Qt Creator en een Desktop-kit met bijbehorende
   compiler en CMake. Gebruik op Windows een compiler die bij je Qt-kit hoort.
2. Open `CMakeLists.txt` via **File → Open File or Project**.
3. Selecteer de Qt 6 Desktop-kit en klik op **Configure Project**.
4. Druk op **Ctrl+R** om te bouwen en te starten.

## Demo

1. Kies **Normaal** en klik op **Meet**. Verwacht 25 °C, 78% en een groene status.
2. Kies **Te warm** en klik op **Meet**. Verwacht 31 °C, 76% en een rode waarschuwing.
3. Kies opnieuw **Normaal** en klik op **Meet**. Controleer of de status weer groen is.
