#ifndef TERRARIUM_H
#define TERRARIUM_H

#include "measurements.h"
#include <optional>

namespace terrarium {

// Vereiste 3: 3. useful and correct encapsulation (explain why)
// De grens en laatste meting zijn privé. De GUI vraagt de status op,
// zodat temperatuurcontrole op één plek gebeurt.
// Vereiste 6: 6. useful and correct object composition (explain why)
// Terrarium bezit zijn laatste Measurement als waarde in een optional.
// Daardoor blijft de meting beschikbaar als de meetbron wordt gewisseld.
class Terrarium {
public:
    void record(Measurement measurement) { latest_ = measurement; }

    const std::optional<Measurement>& latest() const { return latest_; }

    bool isTooWarm() const
    {
        return latest_ && latest_->temperature > maximumTemperature_;
    }

private:
    double maximumTemperature_ = 28.0;
    std::optional<Measurement> latest_;
};

}
#endif
