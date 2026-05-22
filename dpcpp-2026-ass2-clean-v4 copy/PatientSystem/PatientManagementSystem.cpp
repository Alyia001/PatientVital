#include "PatientManagementSystem.h"
#include "patientFileLoaderAdapter.h"
#include "CompositePatientLoader.h"
#include "AlertCalc.h"
#include "CordycepsStrategy.h"
#include "KepralsStrategy.h"
#include "AndroedaStrategy.h"
#include <iostream>
#include <map>
#include <tuple>

#include "Patient.h"
#include "PatientDatabaseLoader.h"
#include "Vitals.h"

#include "GPNotificationSystemFacade.h"
#include "HospitalAlertSystemFacade.h"


#include "HospitalObserver.h"
#include "GPObserver.h"

using namespace std;


PatientManagementSystem::PatientManagementSystem() :
	_patientDatabaseLoader(std::make_unique<PatientFileLoaderAdapter>()),
	_hospitalAlertSystem(std::make_unique<HospitalAlertSystemFacade>()),
	_gpNotificationSystem(std::make_unique<GPNotificationSystemFacade>())
{
	auto loader =std::make_unique<CompositePatientLoader>();
    loader->addLoader(std::make_unique<PatientDatabaseLoader>());
    loader->addLoader(std::make_unique<PatientFileLoaderAdapter>());

    _patientDatabaseLoader = std::move(loader);
	_patientDatabaseLoader->initialiseConnection();

	addAlertObserver(new HospitalObserver());
	addAlertObserver(new GPObserver());
}



PatientManagementSystem::~PatientManagementSystem()
{
	_patientDatabaseLoader->closeConnection();

	// clear patient memory
	for (Patient* p : _patients) {
		delete p;
	}

	for (PatientAlertObserver* observer : _alertObservers)
	{delete observer;}
	_alertObservers.clear();
}

void PatientManagementSystem::init()
{
	_patientDatabaseLoader->loadPatients(_patients);
	for (Patient* p : _patients) {
		_patientLookup[p->uid()] = p;
	}

	for (Patient* p : _patients) {
		// TODO: do any processing you need here
	}
}

void PatientManagementSystem::run()
{
	printWelcomeMessage();

	bool running = true;
	while (running) {
		printMainMenu();
		int option = 0;
		cin >> option;

		// handle basic errors
		if (cin.bad()) {
			cin.clear();
			cin.ignore();
			continue;
		}

		// switch based on the selected option
		switch (option) {
		case 1:
			printPatients();
			break;
		case 2:
			addVitalsRecord();
			break;
		case 3:
			running = false;
			break;
		}
	}
}

void PatientManagementSystem::addVitalsRecord()
{
	cout << "Patients" << endl;
	printPatients();
	cout << endl;
	cout << "Enter the patient ID to declare vitals for > ";
	
	string pid { "" };
	cin >> pid;
	if (_patientLookup.count(pid)) {
		float bodyTemperature;
		int bloodPressure;
		int heartRate;
		int respitoryRate;

		cout << "enter body temperature: ";
		cin >> bodyTemperature;
		cout << "enter blood pressure: ";
		cin >> bloodPressure;
		cout << "enter heart rate: ";
		cin >> heartRate;
		cout << "enter respitory rate: ";
		cin >> respitoryRate;

		Vitals* v = new Vitals(bodyTemperature, bloodPressure, heartRate, respitoryRate);
		_patientLookup[pid]->addVitals(v);
		AlertCalc* strategy = nullptr;

		if (_patientLookup[pid]->primaryDiagnosis() == Diagnosis::CORDYCEPS_BRAIN_INFECTION){
			strategy= new CordycepsStrategy();
			}
		else if (_patientLookup[pid]->primaryDiagnosis() == Diagnosis::KEPRALS_SYNDROME){
			strategy=new KepralsStrategy();
			}
		else if (_patientLookup[pid]->primaryDiagnosis() == Diagnosis::ANDROMEDA_STRAIN){
			strategy =new AndromedaStrategy();
			}

		if (strategy!= nullptr)
		{
			AlertLevel alertLevel = strategy->calculateAlertLevel(*_patientLookup[pid], *v);
			_patientLookup[pid]->setAlertLevel(alertLevel);
			if (alertLevel == AlertLevel::Red){
				notifyAlertObservers(_patientLookup[pid]);
				}
			delete strategy;
		}
	}
	else {
		cout << "Patient not found" << endl;
	}
}

void PatientManagementSystem::printWelcomeMessage() const
{
	cout << "WELCOME TO HEALTHCO 3000" << endl;
	cout << "------------------------" << endl;
}

void PatientManagementSystem::printMainMenu() const
{
	cout << endl << "Select an option:" << endl;
	cout << "1. List patients" << endl;
	cout << "2. Add vitals record" << endl;
	cout << "3. Quit" << endl;
	cout << "> ";
}

void PatientManagementSystem::printPatients() const
{
	for (Patient* p : _patients) {
		std::cout << *p << std::endl;
	}
}

void PatientManagementSystem::addAlertObserver(PatientAlertObserver* observer){
    _alertObservers.push_back(observer);
	}

void PatientManagementSystem::notifyAlertObservers(Patient* patient)
{
    for (PatientAlertObserver* observer: _alertObservers)
    {
        observer->update(patient);
    }
}
