#include "GPObserver.h"

GPObserver::GPObserver()
    : _gpNotificationSystem{ new GPNotificationSystemFacade() }{

    }

GPObserver::~GPObserver(){
    delete _gpNotificationSystem;
    }

void GPObserver::update(Patient* patient){
    _gpNotificationSystem->sendGPNotificationForPatient(patient);
    }