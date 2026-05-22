#pragma once
#include "Patient.h"

class PatientAlertObserver{
    public:
    virtual ~PatientAlertObserver()=default;
    virtual void update(Patient* patient)=0;
    };