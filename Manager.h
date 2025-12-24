// include your own comments

#ifndef _MANAGER_H_
#define _MANAGER_H_

#include <string>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <fstream> 
#include "Person.cpp"

using namespace std;

class Manager: public Person
{   public:
        // constructor should initialise name and registration number using arguments
        Manager(const string &name, int regNo);

	// method to return registration number
	int getRegNo() const;

	// Rrests the banned words or phrases list
        void resetModerationContent();

        // add new banned word or phrase
        void addBlockedContent(const string& word);

        // allows to manager adding other managers
        void addAnotherManager(const string& name, int regNo);

        // the first one allows to set the sample file, the other one, helps the manager keep tracking of the name of the current sample file
        void setSampleFile(const string& configFile);
        static string getSampleFile(const std::string& configFile);

    private:
	   int regNo;
	   string name;
};

#endif
