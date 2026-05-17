#pragma once
#include "AlertCalc.h"

class AndromedaStrategy :public AlertCalc{
    public:
        virtual AlertLevel calculateAlertLevel(
            const Patient& patient,
            const Vitals& vitals
        ) const override;
        };