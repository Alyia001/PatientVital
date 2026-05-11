#pragma once
#include "AbstractPatientDatabaseLoader.h"
#include <vector>
#include <memory>
class CompositePatientLoader : public AbstractPatientDatabaseLoader{
    public:
    CompositePatientLoader();
    virtual ~CompositePatientLoader();
    void addLoader(std::unique_ptr<AbstractPatientDatabaseLoader> loader);
    virtual void initialiseConnection()override;
    virtual void loadPatients(std::vector<Patient*>& patientIn) override;
    virtual void closeConnection() override;

    private:
    std::vector<std::unique_ptr<AbstractPatientDatabaseLoader>> _loaders;
};