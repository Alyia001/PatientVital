#include "patientFileLoaderAdapter.h"

PatientFileLoaderAdapter::PatientFileLoaderAdapter()
    : _fileLoader{ new PatientFileLoader() }
{
}
PatientFileLoaderAdapter::~PatientFileLoaderAdapter()
{
    delete _fileLoader;
}
void PatientFileLoaderAdapter::initialiseConnection()
{
}

void PatientFileLoaderAdapter::loadPatients(std::vector<Patient*>& patientIn)
{
    std::vector<Patient*> filePatients = _fileLoader->loadPatientFile("patients.txt");
    for (Patient* patient : filePatients){
        patientIn.push_back(patient);
    }
}
void PatientFileLoaderAdapter::closeConnection()
{
}