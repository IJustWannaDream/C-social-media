
#include "User.cpp"     //User.cpp already includes manager.cpp (to get the current sampe file's name) and readpost.cpp (to make use of the custom iterator behaving like a linked list)



using namespace std;

// This is the Moderation Engine
string moderationEngine(const string &post, const string &bannedWordsFile)
{
    vector<string> bannedPhrases;       //the vector will hold the banned content retrieved from the filed
    ifstream file(bannedWordsFile);

    // Load banned phrases (including multi-word phrases) from the file 
    if (!file)
    {
        cerr << "Error: Could not open banned words file!" << endl;     //proper error handling
        return post;
    }

    string phrase;
    while (getline(file, phrase))
    {
        transform(phrase.begin(), phrase.end(), phrase.begin(), ::tolower); //lowercasing everything and triming whitespaces
        bannedPhrases.push_back(phrase);
    }
    file.close();

    string lowerPost = post;
    transform(lowerPost.begin(), lowerPost.end(), lowerPost.begin(), ::tolower); //same thing for the posts
    bool isModerated = false;       //boolean that will help us track wether a post has been moderated, or not

    for (const auto &bannedPhrase : bannedPhrases) //now we will iterate throw banned phrases
    {
        size_t pos = lowerPost.find(bannedPhrase);
        while (pos != string::npos)
        {
            isModerated = true;

            // Construct a censored version of the banned phrase (using the XXX notation)
            string censoredPhrase;
            for (char ch : bannedPhrase)
            {
                if (ch == ' ')
                {
                    censoredPhrase += ' '; // Keep spaces intact, no need to censore them
                }
                else
                {
                    censoredPhrase += 'X'; // Replace non-space characters with 'X' (of any censored word)
                }
            }
            lowerPost.replace(pos, bannedPhrase.size(), censoredPhrase);  //then replace the uncensored words witht eh censored one

            pos = lowerPost.find(bannedPhrase, pos + censoredPhrase.size()); //update lower post to find other occurences of the censored phrase
        }
    }

    if (isModerated)
    {
        lowerPost += " #moderatedpost";  //a moderated post will have this tag at the end of it
    }

    return lowerPost;
}


//This is the template function that allows user or manager to logic, or register new useers
template <typename T>
T *login(const string &file)
{   //this will use a try catch structure
    try
    {
        string username;
        cout << "Enter your username: "; 
        getline(cin, username);
        string formattedUsername = "(" + username + ")"; //we also add parenthesis, this will help storing user name with whitespacing and parsin them when loggin in
        ifstream inputFile(file);
        if (!inputFile)
        {
            throw runtime_error("Error: Could not open file: " + file);         //opening the file
        }

        string line;
        unordered_set<int> regNoSet; // To track registration numbers (a set is used to avoid duplicates)

        while (getline(inputFile, line))
        {
            istringstream iss(line);
            int regNo;
            string storedUsername;

            // Read the registration number and the full username as a single token
            iss >> regNo;
            getline(iss >> ws, storedUsername);                                              // Read the rest of the line as the username
            storedUsername = storedUsername.substr(0, storedUsername.find_last_of(')') + 1); // Ensure proper formatting: removal of brackets since we are reading from the file

            // This part right here will handle the login of the user 
            if constexpr (is_same<T, User>::value)  //Basically what this line do, is that it checks if T is the same type as user, value is a boolean that indicates wether this statement is true or false
            {
                float accumScore = 0.0, avgScore = 0.0;
                int numOfModeratedPosts = 0;
                iss >> accumScore >> avgScore >> numOfModeratedPosts;   //parse from the file from the given from

                // Add regNo to the set for duplicate check (to avoid any duplicates when a new user is added)
                regNoSet.insert(regNo);

                if (formattedUsername == storedUsername)        //the login just compares the usernames
                {
                    inputFile.close();
                    cout << "Welcome back, " << username << "!" << endl; // Remove parentheses for display
                    return new T(username, regNo, numOfModeratedPosts);
                }
            }

            // Handle Manager login
            if constexpr (is_same<T, Manager>::value)  //same principle as seen previously
            {
                // Add regNo to the set for duplicate check
                regNoSet.insert(regNo);

                if (formattedUsername == storedUsername)  //also prettty much same logic, but for the managers
                {
                    inputFile.close();
                    cout << "Welcome, Manager " << username << "!" << endl; // Remove parentheses for display
                    return new T(username, regNo);   //a new manager object is created if it matches
                }
            }
        }

        inputFile.close();

        // If user is not found, create a new one (only for User), this is basically the registration features
        if constexpr (is_same<T, User>::value)
        {
            cout << "User not found. Creating a new user...\n";
            int regNo;
            while (true)
            {
                cout << "Enter your registration number: ";     //promt the user to enter a reg no
                cin >> regNo;
                cin.ignore(); // Clear buffer

                // Check for duplicate registration number
                if (regNoSet.find(regNo) != regNoSet.end())
                {
                    cout << "Error: Registration number already exists. Please enter a different number.\n";   //dupplicates are not allowed
                }
                else
                {
                    break; // Valid registration number
                }
            }

            // Append the new user to the file
            ofstream outputFile(file, ios::app);
            if (!outputFile)
            {
                throw runtime_error("Error: Could not open file for writing: " + file);
            }
            outputFile << regNo << " " << formattedUsername << " 0.0 0.0 0\n";
            cout << "User \"" << username << "\" added successfully with RegNo: " << regNo << endl; // Display username without parentheses, sign that he was added successfully
            outputFile.close();

            return new T(username, regNo, 0); // Return newly created user without parentheses
        }

        if constexpr (is_same<T, Manager>::value)       //also only existing managers can log in
        {
            throw runtime_error("Manager not found. Only existing managers are allowed.");
        }

        return nullptr; // This line should never be reached
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
        throw; // Re-throw the exception to propagate errors if needed (extra)
    }
}

int main()
{       cout<<"Moderating the post file... (This might take a while based on the post file size) \n";
    try
    {      //here the files used to run this program, please dont touch any of those

        string *usersFile       = new string("users.txt");          //file containing the users
        string *managersFile    = new string("managers.txt");       //file contatining the managers
        string *configFile      = new string("config.txt"); // File to track the sample file
        string *bannedWordsFile = new string("banned_words.txt");       //file contatinin the moderated content

        
        try     //so we want to moderate the posts each time we run the program
        {   
            // sampleFile pointer
            string *sampleFile = new string(Manager::getSampleFile(*configFile));           
            ifstream *inputFile = new ifstream(*sampleFile);
            if (!inputFile->is_open())
            {
                delete inputFile;
                throw runtime_error("Error: Could not open posts file: " + *sampleFile);
            }

            // moderatedPosts pointer, 
            vector<string> *moderatedPosts = new vector<string>;
            // post pointer
            string *post = new string;

            // Read lines into 'moderatedPosts'
            while (getline(*inputFile, *post))
            {
                moderatedPosts->push_back(moderationEngine(*post, *bannedWordsFile));  //each line is going to be stored in the post file, after being censored
            }
            inputFile->close();
            delete inputFile;
            delete post;

            ofstream *outputFile = new ofstream(*sampleFile, ios::trunc); //the output file is the sample file contaitning th eposts..
            if (!outputFile->is_open())
            {
                delete outputFile;
                delete moderatedPosts;
                delete sampleFile;
                throw runtime_error("Error: Could not write to posts file: " + *sampleFile);
            }
            for (auto &mPost : *moderatedPosts)
            {
                *outputFile << mPost << endl;           // we just write down the moderated posts back
            }
            outputFile->close();

            delete outputFile;
            delete moderatedPosts;
            delete sampleFile;

            cout << "Posts file moderated successfully based on banned words.\n";   //success message 
        }
        catch (const exception &e)
        {
            cerr << e.what() << endl;
        }
        cout << "Are you a Manager? (yes/no): ";  //The program will firstly ask wether you are a user or a manager
        string *role = new string;
        cin >> *role;
        cin.ignore();

        bool *isManager = new bool((*role == "yes"));  //depending on your answer, this will trigger a boolean that will display  to you your menu and the possible operations you can do

        if (*isManager)
        {
            // HERE IS THE MANAGER LOGIC
            Manager *manager = login<Manager>(*managersFile);

            int *option = new int;
            while (true)
            {
                cout << "\n\nManager Options:\n"
                     << "1. Reset Moderation Content\n"
                     << "2. Add Blocked Content\n"
                     << "3. Add Another Manager\n"
                     << "4. Get the Sample File\n"
                     << "5. Set the Sample File\n"
                     << "6. Exit the Program\n";
                cout << "Choose an option: ";
                cin >> *option;
                cin.ignore(); 

                //Now its quite straightforward, depending on the option, a method defined in the user/manager class will be called!

                switch (*option)
                {
                case 1:
                {
                    cout << "Resetting moderation content...\n";
                    manager->resetModerationContent();      //approprite method
                    break;
                }

                case 2:
                {
                    cout << "Adding blocked content...\n";
                    string *word = new string;
                    cout << "Enter the word or phrase to block: ";   //here the manager can input a word or sentence he wants it to be censored in the sample file
                    getline(cin, *word);
                    manager->addBlockedContent(*word);
                    cout << "Blocked content added: " << *word << endl;    //successfull moderation
                    cout<<"Moderating the post file... (This might take a while based on the post file size) \n";

                    

                    // after adding new banned content, the post file will be remoderated
                    //same logic as previously done, no need to comment it again...
                    try
                    {
                        string *sampleFile = new string(Manager::getSampleFile(*configFile));
                        ifstream *inputFile = new ifstream(*sampleFile);
                        if (!inputFile->is_open())
                        {
                            delete inputFile;
                            delete sampleFile;
                            delete word;
                            throw runtime_error("Error: Could not open posts file: " + *sampleFile);
                        }

                        vector<string> *moderatedPosts = new vector<string>;
                        string *post = new string;
                        while (getline(*inputFile, *post))
                        {
                            moderatedPosts->push_back(moderationEngine(*post, *bannedWordsFile));
                        }
                        inputFile->close();
                        delete inputFile;
                        delete post;

                        ofstream *outputFile = new ofstream(*sampleFile, ios::trunc);
                        if (!outputFile->is_open())
                        {
                            delete outputFile;
                            delete moderatedPosts;
                            delete sampleFile;
                            delete word;
                            throw runtime_error("Error: Could not write to posts file: " + *sampleFile);
                        }

                        for (auto &mPost : *moderatedPosts)
                        {
                            *outputFile << mPost << endl;
                        }
                        outputFile->close();
                        delete outputFile;
                        delete moderatedPosts;
                        delete sampleFile;

                        cout << "Posts file re-moderated successfully based on updated banned words.\n";
                    }
                    catch (const exception &e)
                    {
                        cerr << e.what() << endl;
                    }

                    delete word;
                    break;
                }

                case 3:
                {
                    cout << "Adding another manager...\n";   //here  is where we add a new manager
                    string *newManagerName = new string;        //prompt for its name and id
                    int *newManagerRegNo = new int;

                    cout << "Enter the new manager's name: ";
                    getline(cin, *newManagerName);

                    cout << "Enter the new manager's registration number: ";
                    cin >> *newManagerRegNo;
                    cin.ignore(); // Clear buffer

                    manager->addAnotherManager(*newManagerName, *newManagerRegNo);      //call our existing methods...

                    delete newManagerName;
                    delete newManagerRegNo;
                    break;
                }

                case 5:
                {
                    cout << "Setting the sample file...\n";     //this is the option where user can change the sample file
                    manager->setSampleFile(*configFile);
                    break;
                }

                case 4:
                {
                    cout << "Getting the current sample file...\n";
                    string sampleFile = manager->getSampleFile(*configFile);        //this is to let know the logged inn manag"er of the current sample file's name
                    cout << "Current sample file: " << sampleFile << endl;
                    break;
                }

                case 6:
                {
                    cout << "Exiting program...\n";
                    delete manager;
                    delete option;
                    // Clean up everything created at the start from the heap
                    delete role;
                    delete isManager;
                    delete usersFile;
                    delete managersFile;
                    delete configFile;
                    delete bannedWordsFile;
                    return 0;
                }

                default:
                    cout << "Invalid option. Please try again.\n";
                    break;
                }
            }

            // (We never get here in manager flow due to while(true),
            //  but if we did, we'd need to delete manager/option again.)
        }
        else
        {
            // THEN comese the USER LOGIC
            User *user = login<User>(*usersFile);

            int *option = new int;
            while (true)
            {
                cout << "\n\nUser Options:\n"
                     << "1. Read/Write Post\n"
                     << "2. View Your Statistics\n"
                     << "3. Display Top 10 Most Problematic Users\n"
                     << "4. Exit the Program\n";
                cout << "Choose an option: ";
                cin >> *option;
                cin.ignore(); // Clear buffer

                switch (*option)
                {
                case 1:
                {
                    // SUBMENU FOR READING/WRITING (when choosing the option 1, then another subsubmenu to either read another post or report the post)
                    cout << "Reading/Writing post...\n";
                    cout << "  1) Write a post\n";
                    cout << "  2) Read existing posts\n";
                    cout << "Select an action: ";
                    int *subOption = new int;
                    cin >> *subOption;
                    cin.ignore(); // clear buffer

                    if (*subOption == 2)
                    {
                        try
                        {
                            string *sampleFileForReading = new string(Manager::getSampleFile(*configFile));     //get the sample file as usua
                            ReadPosts readPosts(sampleFileForReading->c_str());
                            cout << "\n--- Reading Posts ---\n";

                            user->readPost(readPosts);          //call the read post method

                            cout << "--- End of Reading Session ---\n\n";

                            delete sampleFileForReading;
                        }
                        catch (const exception &e)
                        {
                            cerr << "Error: " << e.what() << endl;
                        }
                        delete subOption;
                        break;
                    }
                    else if (*subOption == 1)
                    {
                        cout << "You chose to write a post. Proceeding...\n";
                        string *sampleFile = new string(Manager::getSampleFile(*configFile));       //get the sample file, to where to write the post, calling the predefined method
                        user->writePost(*user, *sampleFile);
                        delete sampleFile;
                        delete subOption;
                        break;
                    }
                    else
                    {
                        cout << "Invalid selection. Proceeding to write a post by default...\n";
                        string *sampleFile = new string(Manager::getSampleFile(*configFile));
                        user->writePost(*user, *sampleFile);
                        delete sampleFile;          //if the user enters an invalid option in the submenu, its going to trigger the writing of a post a  default opetion
                        delete subOption;
                        break;
                    }
                }

                case 2:
                {       //user viewing his own statistics
                    cout << "Viewing statistics...\n";
                    try
                    {
                        user->reputation_scores.clear();
                        user->numOfModeratedPosts = 0;      //clear the multimap, and the number of moderated post

                        ifstream *reportedFile = new ifstream("reported.txt");
                        if (!reportedFile->is_open())
                        {
                            delete reportedFile;
                            throw runtime_error("Error: Could not open reported.txt.");     //make sure that reported.txt (file contatining the moderated post ) is open
                        }

                        string *sampleFile = new string(Manager::getSampleFile(*configFile));
                        ReadPosts readPosts(sampleFile->c_str());

                        ifstream *postFile = new ifstream(*sampleFile);
                        if (!postFile->is_open())                   //Makes sure that the sample file is open
                        {
                            delete postFile;
                            delete sampleFile;
                            delete reportedFile;
                            throw runtime_error("Error: Could not open " + *sampleFile);
                        }

                        string *line = new string;
                        unordered_set<string> *processedPostIDs = new unordered_set<string>;   //to store the post written by the user (only their ID is needed)

                        while (getline(*reportedFile, *line))
                        {
                            istringstream iss(*line);           //first we update by reading from reported.txt
                            int regNo;
                            long long postID;                                 //If a user has a post in reported.txt, it's going to consider it's reputation score, and take the float that is at the end of it 
                            float reputationScore;                            //and ignore the one who was in a sample file
                            iss >> regNo >> postID >> reputationScore;        // since we dont want to count the same post twice, so if present in reported.txt count it and skip it later when provessing the sample file

                            if (regNo == user->getRegNo())
                            {
                                string postIDStr = to_string(postID);
                                if (processedPostIDs->find(postIDStr) == processedPostIDs->end())
                                {
                                    user->addScore(reputationScore, postIDStr);
                                    processedPostIDs->insert(postIDStr);
                                }
                            }
                        }
                        reportedFile->close();
                        delete reportedFile;

                        while (getline(*postFile, *line))           //and now we read from the sample file after the processing of reported.txt
                        {
                            istringstream iss(*line);
                            int regNo;
                            long long postID;
                            string postContent;
                            string timestamp;

                            iss >> regNo >> postID;
                            getline(iss >> ws, postContent, '\t');
                            getline(iss >> ws, timestamp);

                            if (regNo == user->getRegNo())          //the detection is done by using the userr ID
                            {
                                string postIDStr = to_string(postID);
                                if (processedPostIDs->find(postIDStr) == processedPostIDs->end())       //we compare the ID of the generated post with each ID of posts in users.txt
                                {
                                    user->addScore(100.0f, postIDStr);
                                    processedPostIDs->insert(postIDStr);            //all the posts in the sample file have a reputationo of 100 as a default value
                                }

                                if (line->find("#moderatedpost") != string::npos)
                                {
                                    user->numOfModeratedPosts++;            //And the posts marked as "moderatedpost" will increase the counter
                                }
                            }
                        }
                        postFile->close();
                        delete postFile;
                        delete line;
                        delete processedPostIDs;

                        user->updateAccumulativeScore(0.0f);        //we also update the internal values of the user object 

                        cout << "Updated scores - Accumulative: "
                             << user->accumulative_reputation_score
                             << ", Average: " << user->average_reputation_score << endl;        //print the updated values

                        ifstream *inputFile = new ifstream(*usersFile);
                        if (!inputFile->is_open())
                        {
                            delete inputFile;
                            delete sampleFile;
                            throw runtime_error("Error: Could not open users.txt for reading.");
                        }

                        vector<string> *userLines = new vector<string>;  //this vector holds the lines in users.txt (info of each user)
                        bool *userUpdated = new bool(false);
                        line = new string;

                        while (getline(*inputFile, *line))
                        {
                            istringstream iss(*line);
                            int regNo;
                            string userName;
                            float accumScore, avgScore;
                            int numOfModeratedPosts;

                            iss >> regNo;
                            getline(iss >> ws, userName, ')');
                            userName += ')';
                            iss >> accumScore >> avgScore >> numOfModeratedPosts;  //we parse each line

                            if (regNo == user->getRegNo())          //and when we finally find the one that matches the user's ID
                            {
                                ostringstream updatedLine;
                                updatedLine << regNo << " " << userName << " "
                                            << user->accumulative_reputation_score << " "
                                            << user->average_reputation_score << " "
                                            << user->numOfModeratedPosts;                   //we  update the file

                                userLines->push_back(updatedLine.str());
                                *userUpdated = true;
                            }
                            else
                            {
                                userLines->push_back(*line);
                            }
                        }
                        inputFile->close();
                        delete inputFile;
                        delete line;

                        if (!(*userUpdated))
                        {
                            delete userLines;
                            delete userUpdated;
                            delete sampleFile;
                            throw runtime_error("Error: Logged-in user not found in users.txt.");           //error handling in case of an update did not go well
                        }

                        ofstream *outputFile = new ofstream(*usersFile, ios::trunc);
                        if (!outputFile->is_open())
                        {
                            delete outputFile;
                            delete userLines;
                            delete userUpdated;
                            delete sampleFile;
                            throw runtime_error("Error: Could not open users.txt for writing.");            //or that the file could not be open in for writing
                        }

                        for (auto &uLine : *userLines)
                        {
                            *outputFile << uLine << endl;  //we write back all the lines in place to the file
                        }
                        outputFile->close();
                        delete outputFile;
                        delete userLines;
                        delete userUpdated;
                        delete sampleFile;

                        // Show stats
                        user->viewStatistics(*user);  //then we finally call out defined method to display our results
                    }
                    catch (const exception &e)
                    {
                        cerr << "Error: " << e.what() << endl;
                    }
                    break;
                }

                case 3:
                {       //displaying the top 10 most problematic users
                    cout << "Displaying Top 10 Most Problematic Users...\n";
                    try
                    {
                        string *sampleFile = new string(Manager::getSampleFile(*configFile));
                        ReadPosts readPosts(sampleFile->c_str());                   //open the sample file

                        vector<User> *users = new vector<User>;         
                        ifstream *inputFile = new ifstream(*usersFile);
                        if (!inputFile->is_open())
                        {
                            delete sampleFile;
                            delete users;
                            delete inputFile;
                            throw runtime_error("Error: Could not open users file.");       //error handling
                        }

                        string *line = new string;
                        while (getline(*inputFile, *line))      //from the users.ttx file, we retrieve the infos of the users
                        {
                            istringstream iss(*line);
                            int regNo;
                            string userName;
                            float accumScore = 0.0f;
                            float avgScore   = 0.0f;
                            int numOfModeratedPosts = 0;

                            iss >> regNo;
                            getline(iss >> ws, userName, ')');
                            userName += ')';            //ensure correct parsin by removal of parentheses
                            iss >> accumScore >> avgScore >> numOfModeratedPosts;

                            User tempUser(
                                userName.substr(1, userName.size() - 2),  //here is the part responsible of their removal*
                                regNo,
                                numOfModeratedPosts
                            );
                            tempUser.accumulative_reputation_score = accumScore;
                            tempUser.average_reputation_score     = avgScore;

                            users->push_back(tempUser);     //so now we have a vector of users
                        }
                        inputFile->close();
                        delete inputFile;
                        delete line;

                        user->displayTop10MostProblematicUsers(readPosts, *users);      //then we call our display 10 problematic users so it can sort it for use

                        delete users;
                        delete sampleFile;
                    }
                    catch (const exception &e)
                    {
                        cerr << "Error: " << e.what() << endl;
                    }
                    break;
                }

                case 4:
                {
                    cout << "Exiting program...\n";
                    delete user;   // free user
                    delete option; // free the option pointer
                    // Also free everything created at the start
                    delete role;
                    delete isManager;
                    delete usersFile;
                    delete managersFile;
                    delete configFile;
                    delete bannedWordsFile;
                    return 0;
                }

                default:
                {
                    cout << "Invalid option. Please try again.\n";
                    break;
                }
                }
            }
        }
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
        return 1; // Exit with error
    }

    return 0;
}
