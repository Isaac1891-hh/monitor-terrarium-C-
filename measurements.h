#ifndef MEASUREMENTS_H
#define MEASUREMENTS_H

namespace terrarium {

struct Measurement {
    double temperature;
    double humidity;
};

// Vereiste 2: 2. useful and correct abstraction (explain why)
// read() geeft elke bron hetzelfde contract. De aanroeper werkt met een
// Measurement en hoeft niet te weten hoe de bron aan beide waarden komt.
// Vereiste 7: 7. useful and correct base class
// SensorSource biedt een gemeenschappelijke interface en een virtuele
// destructor zodat de GUI concreet sensorgedrag via een basistype kan beheren.
// Vereiste 8: 8. useful and correct abstract base class
// Door read() puur virtueel te maken kan een bron zonder meetgedrag
// niet worden aangemaakt.
// Vereiste 9: 9. useful and correct virtual function
// De virtuele read() roept via het basistype de implementatie van de
// geselecteerde meetbron aan.
class SensorSource {
public:
    virtual ~SensorSource() = default;
    virtual Measurement read() const = 0;
};

// Vereiste 4: 4. useful and correct inheritance (explain why)
// Beide scenario's zijn meetbronnen. Door te erven van SensorSource
// kunnen ze dezelfde meetactie in de GUI bedienen met eigen meetwaarden.
class NormalSensor final : public SensorSource {
public:
    Measurement read() const override { return {25.0, 78.0}; }
};

class WarmSensor final : public SensorSource {
public:
    Measurement read() const override { return {31.0, 76.0}; }
};

}
#endif
