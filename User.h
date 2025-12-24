// include your own comments

#ifndef _USER_H_
#define _USER_H_

#include <string>
#include <map>
#include <stdexcept>
#include <vector>
#include "ReadPost.cpp"
#include "Manager.cpp"

using namespace std;

class NoScoreException : public exception
{
public:
    // Override the what() method from std::exception
    const char* what() const noexcept override
    {
        return "No score found (NoScoreException)."; 
    }
};

class User : public Person
{
public:
	// constructor should initialise name and registration number using arguments
	// and initialise score map to be empty
	User(const string &name, int regNo, int numOfModeratedPosts);

	// method to return registration number
	int getRegNo() const;

	// method to add the score to the map
	void addScore(float score, string twit);

	// method to update the accumulative score map
	// should throw NoScoreException if user has no tweet yet
	bool updateAccumulativeScore(float score);
	
	void readPost(ReadPosts &readPosts); //method that allows the user to read a random post, either report it or continue reading it

	void writePost(User &user, const string &file_name);	//method allowing the user to write down a post of max 140 characters, adn append it to the post file

	void viewStatistics(User &user);

	void displayTop10MostProblematicUsers(const ReadPosts &readPosts, vector<User> &users); //methods that allows the display of themost problematic users

public:
	int regNo;
	int numOfModeratedPosts;	//this an additional member, will be useful when trying to break the tie between users with 0 of reputation score
	string name;
	multimap<string, float> reputation_scores; // scores map, with each in range 0.0 to 100.0, and a tweet
	float accumulative_reputation_score;
	float average_reputation_score;

	// friend function to output details of user to stream
	// output to be defined and formated by you
	// if the user has no scores "has no scores" should be output instead of the scores
	friend ostream &operator<<(ostream &str, const User &s);
};

#endif
