#include "PatientFileLoader.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <ctime>
#include <vector>
#include "Patient.h"
#include "Vitals.h"

using namespace std;

std::vector<string> splitString(const string& text,char splitChar){
    vector<string> parts;
    stringstream stream(text);
    string part;
    while (getline(stream,part,splitChar)){
        parts.push_back(part);

    }
    return parts;
}

std::vector<Patient*> PatientFileLoader::loadPatientFile(const std::string& file){
	vector<Patient*> patients{};

    std::ifstream inFile(file);
    if (inFile.is_open()) {
        // TODO: load your file here
        string line;
        while (getline(inFile, line))
        {
            if (line.empty()){
                continue;
            }
            vector<string> patientParts = splitString(line, '|');
            if (patientParts.size() < 4){
                continue;
            }
            string patientId= patientParts[0];
            string nameText =patientParts[1];
            string birthdayText= patientParts[2];
            string diseaseText =patientParts[3];
            vector<string> nameParts=splitString(nameText, ',');

            if (nameParts.size()<2){
                continue;
            }
            string lastName = nameParts[0];
            string firstName =nameParts[1];
            std::tm birthday= {};
            std::stringstream birthdayStream(birthdayText);
            birthdayStream >>std::get_time(&birthday, "%d-%m-%Y");
            Patient* patient=new Patient(firstName,lastName, birthday);
            patient->addDiagnosis(diseaseText);
            if (patientParts.size() >= 5 && !patientParts[4].empty())
            {
                vector<string> vitalsList = splitString(patientParts[4], ';');

                for (string vitalsText:vitalsList)
                {
                    vector<string> vitalsParts=splitString(vitalsText,',');
                    if (vitalsParts.size()==4)
                    {
                        float bodyTemperature= stof(vitalsParts[0]);
                        int bloodPressure= stoi(vitalsParts[1]);
                        int heartRate =stoi(vitalsParts[2]);
                        int respiratoryRate = stoi(vitalsParts[3]);

                        Vitals* vitals = new Vitals(
                            bodyTemperature,
                            bloodPressure,
                            heartRate,
                            respiratoryRate
                        );
                        patient->addVitals(vitals);
                    }
                }
            }
            patients.push_back(patient);
            }

        }
                    return patients;

}
