#pragma once
#include "patientObserver.h"
#include "GPNotificationSystemFacade.h"

class GPObserver :public PatientAlertObserver{
    public:
        GPObserver();
        virtual ~GPObserver();
        virtual void update(Patient* patient) override;

    private:
        GPNotificationSystemFacade* _gpNotificationSystem;
        };