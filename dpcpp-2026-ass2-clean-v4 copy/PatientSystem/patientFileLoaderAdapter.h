#pragma once
#include "AbstractPatientDatabaseLoader.h"
#include "PatientFileLoader.h"
class PatientFileLoaderAdapter : public AbstractPatientDatabaseLoader{
    public:
        PatientFileLoaderAdapter();
        virtual ~PatientFileLoaderAdapter();
        virtual void initialiseConnection() override;
        virtual void loadPatients(std::vector<Patient*>& patientIn) override;
        virtual void closeConnection()override;
    private:
    PatientFileLoader* _fileLoader;
    };