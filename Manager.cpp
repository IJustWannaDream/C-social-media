#include "Manager.h"   // Ensure Manager.h is included for class declaration



using namespace std;

// Constructor to initialize the Manager with name and registration number
Manager::Manager(const string &name, int regNo) 
    : Person(name), // calls base class contructor
      name(name), 
      regNo(regNo) 
{}

//getter methods for the reg no
int Manager::getRegNo() const {
    return regNo;
}

// resetting the list of banned phrases or wors
void Manager::resetModerationContent() {
    ofstream file("banned_words.txt", ios::trunc); // simply truncate the file to clear its contents
    if (!file) {
        cerr << "Error: Could not open file banned_words.txt for resetting." << endl;
        return;
    }
    file.close();
    cout << "All banned words have been cleared successfully." << endl;
}

// adding a blocked word or phrase to the banned content list
void Manager::addBlockedContent(const string& word) {
    ofstream file("banned_words.txt", ios::app); // the file will be opened in append mode
    if (!file) {
        cerr << "Error: Could not open file banned_words.txt for adding content." << endl;
        return;
    }
    file << word << endl; // then write the blocked content back to the file
    file.close();
    cout << "Blocked content \"" << word << "\" added successfully." << endl;
}

// adding a a new manager (name + registration number) to the list of managers
void Manager::addAnotherManager(const string& name, int regNo) {
    // Check for duplicate registration number
    ifstream inputFile("managers.txt");
    if (!inputFile) {
        cerr << "Error: Could not open file managers.txt for reading." << endl; //proper error handling
        return;
    }

    string line;
    int existingRegNo;
    while (getline(inputFile, line)) {
        istringstream iss(line);
        iss >> existingRegNo;

        if (existingRegNo == regNo) {
            cerr << "Error: Registration number " << regNo << " already exists. Please choose a different number." << endl;   //also make suere of the uniqueness of the provided ID by the user
            inputFile.close();
            return;
        }
    }
    inputFile.close();

    // If no duplicate is found, proceed to add the manager (no errors trigered)
    ofstream outputFile("managers.txt", ios::app); // we open the file in append mode
    if (!outputFile) {
        cerr << "Error: Could not open file managers.txt for adding a manager." << endl;
        return;
    }

    // Automatically format the manager's name with parentheses (this format logic makes the handling of whitespaces easier)
    string formattedName = "(" + name + ")";

    outputFile << regNo << " " << formattedName << endl; // Write the formatted name and registration number to the file, and close it
    outputFile.close();

    cout << "Manager \"" << name << "\" with registration number " << regNo << " added successfully." << endl;
}


void Manager::setSampleFile(const string& configFile) {
    //The principle is quite simple: we have a config.txt file that will hold the current name of the sample file.
    //Whenever the manager wants to updated the name, the program will:
    //1-Check the current name of the sample file, and verifies that it matches the name provided by the use
    //2-Takes input of the new name, update the config.txt file and sample file with it

    string currentFileName, newFileName;

    // Prompt user for the current file name, and the new name he wants to give
    cout << "Enter the name of the file you want to rename (Use the (Get Sample File) option if you don't konw the name): ";
    cin >> currentFileName;
    cout << "Enter the new name for the file: ";
    cin >> newFileName;

    // Attempt to rename the file
    if (rename(currentFileName.c_str(), newFileName.c_str()) == 0) {
        cout << "File renamed successfully from " << currentFileName << " to " << newFileName << endl;
        
        ofstream config(configFile, ios::trunc); // Open in truncate mode (each time, we rewrite it from scratch since its not very long)
        if (!config) {
            cerr << "Error: Could not open configuration file for updating.\n";
            return;
        }
        config << "sample_file = " << newFileName << endl;
        config.close();

        cout << "Configuration updated with the new file name: " << newFileName << endl;
    } else {
        perror("Error renaming file"); // Print the system error message
    }
}

string Manager::getSampleFile(const string& configFile) {  //helper method, this is used so we can check the current name of the file before changing it, or if the manager want to check the name of the file himself
    ifstream config(configFile);
    if (!config) {
        throw runtime_error("Error: Could not open configuration file.");
    }
    //the parsing is made by following the specefic choosen format
    string line, key, value;
    while (getline(config, line)) {
        istringstream iss(line);
        if (iss >> key && key == "sample_file") {
            if (iss >> ws && getline(iss, value)) { // Ensure we get the value after '='
                value.erase(0, value.find_first_not_of("= ")); // Remove '=' and any leading spaces
                return value;
            }
        }
    }

    throw runtime_error("Error: Sample file not specified in configuration file.");
}



