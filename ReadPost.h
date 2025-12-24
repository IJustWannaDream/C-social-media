/**
 * ReadPosts Interface for CE221 assignment 2
 *
 * This header defines:
 * - A ReadPosts class that:
 *   - Reads a large text file of platform posts.
 *   - Each record in the file is expected to have the format:
 *     userID postID post_content date/time
 *   - In this simplified version, a "Post" is just a string representing the entire post content
 *     concatenated with postID and datetime as desired.
 *   - Stores posts in a multimap keyed by userID.
 *   - Provides a findPost() function to select a random post.
 *   - Terminates gracefully if the file cannot be opened.
 */

#ifndef READPOSTS_H
#define READPOSTS_H

#include <string>
#include <fstream>
#include <map>
#include <stdexcept>
#include <cstdlib> // For rand(), srand()
#include <iostream>
#include <algorithm>  // for distance and advance if needed
#include <cstdlib>    // for rand(), srand()
#include <ctime>      // for time()
#include <sstream>    // for parsing lines
#include <list>

using namespace std;

class ReadPosts
{
public:
    /**
     * Constructor:
     * Attempts to open the file specified by filename.
     * If the file cannot be opened, print an error and terminate the program.
     *
     * @param filename - a C-string specifying the file name.
     */
    ReadPosts(const char *filename);

    /**
     * Closes the file if open.
     */
    void close();

    /**
     * Reads all posts from the file and stores them into the 'posts' multimap.
     * The expected format per line:
     *   userID postID post_content date/time
     *
     * Example:
     *   user123 456 "Hello world!" 2024-01-12T12:34:56
     *
     * For simplicity, we will assume post_content does not contain spaces.
     * The "Post" here will be a single string that you construct from postID, post_content,
     * and datetime. For instance, you might store something like:
     *   postID + " " + post_content + " " + datetime
     */
    void readAllPosts();

    /**
     * Selects a random post from the 'posts' multimap and returns it as a string.
     * If no posts are available, handle gracefully (e.g., return an empty string or print an error).
     *
     * @return A randomly selected post from the data structure.
     */
    string findPost();

    /**
     * Retrieves a post for the given userID.
     * Returns the first post found for that user, or an empty string if none is found.
     *
     * @param userID - the user ID for which we want to retrieve a post
     * @return A post associated with the given userID, or empty string if not found.
     */
    string getPost(const string &userID) const;


    // Custom iterator class declaration
    class Iterator {
    public:
        // Constructor for the iterator
        Iterator(multimap<string, string>::const_iterator current, multimap<string, string>::const_iterator end);

        // Dereference operator (*)
        pair<const string, string>& operator*();

        // Pointer-like access operator (->)
        pair<const string, string>* operator->();


        // Prefix increment operator (++it)
        Iterator& operator++();

        // Postfix increment operator (it++)
        Iterator operator++(int);

        // Equality operator (==)
        bool operator==(const Iterator& other) const;

        // Inequality operator (!=)
        bool operator!=(const Iterator& other) const;

    private:
        multimap<string, string>::const_iterator current;
    multimap<string, string>::const_iterator end;
    };

    // Methods to return custom iterators
    Iterator begin() const;
    Iterator end() const;


    ////////////
    /////////////
    ///////////
     class ListIterator {
    public:
        // Constructor for the iterator
        ListIterator(list<string>::const_iterator current, list<string>::const_iterator end);
        const string& operator*() const;
        const string* operator->() const;
        ListIterator& operator++();
        ListIterator operator++(int);
        bool operator==(const ListIterator& other) const;
        bool operator!=(const ListIterator& other) const;

    private:
        list<string>::const_iterator current;
        list<string>::const_iterator end;
    };

    // Begin and end methods for the custom list iterator
    ListIterator beginUserPosts() const;
    ListIterator endUserPosts() const;

public:
    ifstream postfile;
    multimap<string, string> posts; // Keyed by userID, value is a string representing the post
    list<string> userPostIDs;            // List of POSTIDs for the logged-in user
};

#endif