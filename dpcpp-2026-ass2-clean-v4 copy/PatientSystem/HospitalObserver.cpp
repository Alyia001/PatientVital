#include "HospitalObserver.h"
HospitalObserver::HospitalObserver()
    : _hospitalAlertSystem{ new HospitalAlertSystemFacade() }{
}

HospitalObserver::~HospitalObserver(){
    delete _hospitalAlertSystem;
    }

void HospitalObserver::update(Patient* patient){
    _hospitalAlertSystem->sendAlertForPatient(patient);
    }