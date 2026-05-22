#pragma once
#include "patientObserver.h"
#include "HospitalAlertSystemFacade.h"

class HospitalObserver : public PatientAlertObserver{
    public:
    HospitalObserver();
    virtual ~HospitalObserver();
    virtual void update(Patient* patient) override;

    private:
    HospitalAlertSystemFacade* _hospitalAlertSystem;
    };