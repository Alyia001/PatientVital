#include "KepralsStrategy.h"

AlertLevel KepralsStrategy::calculateAlertLevel(
    const Patient& patient,
    const Vitals& vitals
) const
{
    int age=patient.age();
    if (age <12 && vitals.HR() > 120){
        return AlertLevel::Red;
        }
    if (age >= 12&& vitals.HR() > 100){
        return AlertLevel::Red;
        }
    return AlertLevel::Green;
}