#pragma once

#include "Patient.h"
#include "Vitals.h"
#include "PatientAlertLevels.h"

class AlertCalc
{
public:
    virtual ~AlertCalc() = default;
    virtual AlertLevel calculateAlertLevel(
        const Patient& patient,
        const Vitals& vitals
    ) const =0;
};