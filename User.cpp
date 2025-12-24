#include "User.h"
#include <iostream>
#include <numeric>   // for accumulate
#include <stdexcept> // for NoScoreException
#include <ctime>     // for time()
#include <cstdlib>   // for rand()
#include <vector>
#include <algorithm>
#include <fstream>
#include <unordered_set>


using namespace std;

User::User(const string &name, int regNo, int numOfModeratedPosts)
    : Person(name), // Call Person constructor
      name(name),
      regNo(regNo),
      accumulative_reputation_score(0),
      average_reputation_score(0),
      numOfModeratedPosts(numOfModeratedPosts) // Use the passed value or default to 0
{
    // the multimap "reputation_scores" will be put to empty by default, when the user object is begin created
}

//  to regetter method to return the registration number
int User::getRegNo() const
{
    return regNo;
}

// Method to add a score to the map with the associated tweet (by using the given format)
void User::addScore(float score, string tweet)
{
    reputation_scores.insert({tweet, score});
}

// Method to update the accumulative reputation score and average reputation score
// (if there is nothing to update)
bool User::updateAccumulativeScore(float score)
{    if (reputation_scores.empty())
    {
        throw NoScoreException(); // No scores available, throw exception
    }
    // Calculate the accumulative reputation score (sum of all reputation scores)
    float total_score =0;
    for (const auto &entry:reputation_scores)
    {
        total_score +=entry.second;  //"second" is the score
    }
    accumulative_reputation_score= total_score;
    // Calculate the average reputation score
    average_reputation_score = total_score / reputation_scores.size();

    return true; // Return true to indicate the update was successful
}

// Overload the << operator to output the user's details, will be used as specified in the assignment
ostream &operator<<(ostream &str, const User &user)
{
    str << "User Name: " << user.name << "\n";
    str << "Registration Number: " << user.regNo << "\n";
    str << "Accumulative Reputation Score: " << user.accumulative_reputation_score << "\n";
    str << "Average Reputation Score Per Post: " << user.average_reputation_score << "\n";
    str << "Number of Moderated Posts: " << user.numOfModeratedPosts << "\n";

    return str;
}

void User::writePost(User &user, const string &file_name)
{
    string post_content;
    // Prompt user for the post content
    cout << "Write your post (max 140 characters): ";
    getline(cin, post_content); // read the entire post directly (hte input)

    // Check if the post is too long
    if (post_content.length() > 140)
    {        cout << "Post is too long. Must be 140 characters or less." << endl; //proper error message if the post is indeed too long
        return;
    }

    // Open the file to append the new post (the samplefile containing all of the posts)
    ofstream post_file(file_name, ios::app);
    if (!post_file)
    {
        cerr << "Error: Could not open file " << file_name << " for writing." << endl;
        return;
    }

    // Seed the random number generator with the current time, this ensures randomness each time this function is called
    srand(static_cast<unsigned int>(time(nullptr)));
    // Generate a random post ID between 10000000000 and 99999999999 
    long long postID = 1000000000LL + (rand() % 9000000000LL);

    // Get the current timestamp, and format it to match the required structure of appended post
    time_t now = time(nullptr);
    tm *localTime = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localTime);

    // Write post details in the desired format: regNo\tpostID\tpost_content\ttimestamp (in the f)
    post_file << user.getRegNo() << "\t" // Registration number
              << postID << "\t"          // Post ID
              << post_content << "\t"    // Post content
              << timestamp << endl;      // Timestamp

    // Close the file
    post_file.close();

    // Add post to the user's internal reputation scores (default score of 50.0)
    user.addScore(50.0, post_content);

    cout << "Post successfully written to the platform." << endl;
}

void User::readPost(ReadPosts &readPosts)
{
    //GET the name of the sample file from the config file, by using the method of the manager class (getSampleFile)
    string configFile ="config.txt"; // File to track the sample file
    string sampleFile =Manager::getSampleFile(configFile);  //Chech the comments of manager.cpp

    readPosts.readAllPosts(); 

    while (true)
    {
        //retrieve a random post, by using the readPost class's method
        string postContent = readPosts.findPost();

        cout << "Retrieved Post Content: \"" << postContent << "\"" << endl; //displaying the post content

        if (postContent == "No posts available.")   //making sure that the post is valid
        {
            cout << postContent << endl;
            return;
        }

        int userID = -1;        //now we find the user that wrote the post randomly displayed
        for (const auto &entry : readPosts.posts)
        {
            // Each 'entry.first' is userID for reminder*
            const string &postDetails = entry.first;
            const string &content = entry.second;

            if (content == postContent)
            {
                try
                {
                    userID = stoi(postDetails); // Extract user ID, remember that in readpost it was stored as a string
                }
                catch (const exception &e)
                {
                    cerr << "[ERROR] Error converting user ID: " << e.what() << endl; //error handling, if the userID could not be econverted
                }
                break;
            }
        }

        if (userID == -1) //
        {
            cerr << "[ERROR] Could not find the user ID for the displayed post." << endl;   // error handling if the user id could not be extracted
            return;
        }

        // now from the sample file itself, we will get the post ID
        ifstream postsFile(sampleFile);
        if (!postsFile)
        {
            throw runtime_error("Error: Could not open " + sampleFile);
        }

        long long postID = -1; //since the post ID is very big...
        string line;
        while (getline(postsFile, line))
        {
            istringstream iss(line);

            // Assuming tab-delimited lines:  userID \t postID \t postContent \t , this ensure a correct parsing from the file
            string userIDStr, postIDStr, filePostContent;
            getline(iss, userIDStr, '\t');
            getline(iss, postIDStr, '\t');
            getline(iss, filePostContent, '\t');

            int fileUserID = stoi(userIDStr);
            long long filePostID = stoll(postIDStr);

            // Check if this line matches our found userID & post content, to spot the correct ID, since a user can write multiple tweets with different ids
            if (fileUserID == userID && filePostContent == postContent)
            {
                postID = filePostID;
                break;
            }
        }
        postsFile.close();

        if (postID == -1)
        {
            cerr << "[ERROR] Could not find the post ID for the displayed post." << endl;  //error handling if the post ID count not be extracted
            return;
        }

        // Display the post’s content along with its IDs, to see all of the details
        cout << "Post ID: " << postID
                  << " | Author ID: " << userID
                  << "\nPost: " << postContent << endl;

        // 7) Ask if user wants another post or to report,  sub menu to read
        cout << "Options:\n";
        cout << "1. Read another post\n";
        cout << "2. Report this post\n";
        cout << "3. Exit\n";

        int choice;
        cin >> choice;
        cin.ignore(); // Clear input buffer

        if (choice == 1)
        {
            continue;
        }
        else if (choice == 2)
        {
            cout << "User chose to report Post ID: " << postID
                      << " by Author ID: " << userID << endl;

            //IMPORTANT:When a user reports a post, the post ID and the userID of the post, will be writtend in reported.txt, with an accumulation score next to it.
            //Each time a post gets reported, it will loose 5 points of reputation

            fstream reportedFile("reported.txt", ios::in | ios::out);  //this is the file contaitning all the reported posts, with their reputation score 
            if (!reportedFile)
            {
                cerr << "[ERROR] Could not open reported.txt.\n";
                return;
            }

            bool postFound = false;
            vector<string> lines;

            // Read reported.txt line by line
            while (getline(reportedFile, line))
            {
                istringstream iss(line);
                int existingAuthorID;
                long long existingPostID;
                float reputationScore;

                iss >> existingAuthorID >> existingPostID >> reputationScore;  //this follows the format in reported.txt

                // Debug: Display the line being checked

                if (existingPostID == postID)
                {
                    // Update the reputation score for the reported post, by deudcing 5 point/report, also it cannot go below 0 as this will make no sense
                    reputationScore = max(0.0f, reputationScore - 5.0f);

                    ostringstream updatedLine;
                    updatedLine << existingAuthorID << " " << postID << " " << reputationScore; //append the updated values 
                    lines.push_back(updatedLine.str());
                    postFound = true;
                }
                else
                {
                    // Keep other lines unchanged
                    lines.push_back(line);
                }
            }

            // If the post was not found, add a new entry
            if (!postFound)
            {
                ostringstream newEntry;
                newEntry << userID << " " << postID << " " << 95.0f; //if its the  time a post is being reported, it's reputation score will be 95, considering that all posts in the samplfe file
                                                                     //having an inital reputation score of a 100 (no reports)       
                lines.push_back(newEntry.str());

            }

            // Rewind and write updated content, straigforward
            reportedFile.close();
            ofstream outFile("reported.txt", ios::trunc);
            for (const auto &updatedLine : lines)
            {
                outFile << updatedLine << "\n";

            }
            outFile.close();
            cout << "Post successfully reported.\n"; //notification of a successfull report
        }
        else if (choice == 3)
        {
            cout << "Exiting readPost.\n";
            return;
        }
        else
        {
            // Debug: Invalid choice
            cout << "Invalid choice. Try again.\n";
        }
    }
}

void User::viewStatistics(User &user)
{
    // check if the user has any posts
    if (user.reputation_scores.empty())
    {
        cout << "You have no posts, so no statistics are available." << endl;
        return;
    }
    //by using STL accumulate, we calculate the scores
    float total_score = accumulate(
        user.reputation_scores.begin(),
        user.reputation_scores.end(),
        0.0f, //sum is set to zero first
        [](float sum, const pair<string, float> &entry)
        {
            return sum + entry.second;      //each time the lambda function called, the second entry of the mutlimap (the score), is added to the predefined sum
        });

    float average_score = total_score / user.reputation_scores.size(); //calculating the average

    // Display the user's statistics
    cout << "Your Statistics:\n";
    cout << "----------------------------\n";
    cout << "Accumulative Reputation Score: " << total_score << endl;
    cout << "Average Reputation Score per Post: " << average_score << endl;
    cout << "Total Number of Posts: " << user.reputation_scores.size() << endl;
    cout << "Number of Moderated Posts: " << user.numOfModeratedPosts << endl; // Display number of moderated posts
}


void User::displayTop10MostProblematicUsers(const ReadPosts &readPosts, vector<User> &users) {
    //sorting
    sort(users.begin(), users.end(), [](const User &a, const User &b) {
        if (a.accumulative_reputation_score == 0 && b.accumulative_reputation_score == 0) {
            return a.numOfModeratedPosts > b.numOfModeratedPosts;           //when a tie at 0 occurs, we break it by seing who has the biggest number of moderated posts
        }

        if (a.accumulative_reputation_score == b.accumulative_reputation_score) {
            return a.reputation_scores.size() < b.reputation_scores.size();   //user with lowest reputation scores is considered as "more problematic"
        }

        return a.accumulative_reputation_score < b.accumulative_reputation_score;
    });

    cout << "Top 10 Most Problematic Users:\n";
    cout << "-----------------------------" << endl;

    // Get the sample file name from the configuration file
    string configFile = "config.txt"; // File to track the sample file
    string sampleFile = Manager::getSampleFile(configFile);

    ifstream sampleFileStream(sampleFile);
    if (!sampleFileStream.is_open()) {
        cerr << "[ERROR] Could not open the sample file: " << sampleFile << endl;
        return;
    }

    for (int i = 0; i < 10 && i < (int)users.size(); ++i) {
        auto user = users[i];

        // Use a local list to hold the PostIDs for this user
        list<string> userPostIDs; 

        // Read through the "posts.txt" file and populate the local list
        sampleFileStream.clear();           
        sampleFileStream.seekg(0, ios::beg); // Rewind the file pointer to the beginning
        string line;
        while (getline(sampleFileStream, line)) {
            istringstream iss(line);
            string userID, postID;

            // Parse the line with tab delimiters
            getline(iss, userID, '\t'); // Extract userID
            getline(iss, postID, '\t'); // Extract postID

            if (userID == to_string(user.getRegNo())) {
                userPostIDs.push_back(postID); // Add PostID to the local list
            }
        }

        // CHALLENGE/ Count posts using the custom list iterator of ReadPost class
        int postCount = 0;
        for (ReadPosts::ListIterator it = ReadPosts::ListIterator(userPostIDs.begin(), userPostIDs.end());
             it != ReadPosts::ListIterator(userPostIDs.end(), userPostIDs.end());
             ++it) {
            postCount++;
        }

        // Fix the display by removing brackets around the username
        if (!user.name.empty() && user.name.front() == '(' && user.name.back() == ')') {
            user.name = user.name.substr(1, user.name.size() - 2);
        }

        // Display user details along with postCount (using the overloaded operator)
        cout << (i + 1) << ". " << user << "Post Count: " << postCount<<"\n" << endl;
    }

    sampleFileStream.close();
}
