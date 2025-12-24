#include "ReadPost.h"


using namespace std;

ReadPosts::ReadPosts(const char *filename)
{
    postfile.open(filename);
    if (!postfile)
    {
        cerr << "Failed to open " << filename << endl;
        exit(1); // Terminate if file cannot be opened
    }

    // Optionally seed the random number generator
    srand(static_cast<unsigned>(time(NULL)));
}

void ReadPosts::close()
{
    if (postfile.is_open())
    {
        postfile.close();
    }
}

void ReadPosts::readAllPosts() {
    if (!postfile.is_open()) {
        cerr << "Error: File is not open. Cannot read posts." << endl;      //error handling if the file is not open
        return;
    }
    string line;
    while (getline(postfile, line)) {
        
        string userID, postID, postContent, dateTime;

        // here we find positions of tab delimiters  (in the file contatining posts)
        size_t firstTab = line.find('\t');
        size_t secondTab = line.find('\t', firstTab + 1);
        size_t thirdTab = line.find('\t', secondTab + 1);

        // Ensure all tabs exist in the correct ordern to avoird parsing errors...
        if (firstTab == string::npos || secondTab == string::npos || thirdTab == string::npos) {
            cerr << "Error: Malformed line, skipping: " << line << endl;
            continue; // Skip invalid lines
        }
        userID = line.substr(0, firstTab);      //extract fields based on postions of the tabbs
        postID = line.substr(firstTab + 1, secondTab - firstTab - 1);
        postContent = line.substr(secondTab + 1, thirdTab - secondTab - 1);
        dateTime = line.substr(thirdTab + 1);

        // Only store the postContent (without postID and dateTime)
        posts.insert({userID, postContent});
    }

    cout << "Finished reading all posts. Total posts: " << posts.size() << endl;
}


string ReadPosts::findPost() {
    if (posts.empty()) {
        return "No posts available.";  //means that the multimap if empty
    }
    static unsigned counter = 0; // A static counter that increments with each call

    // Seed the random number generator and the counter, this ensure randomness
    srand(static_cast<unsigned>(time(0)) + counter++);

    // Generate a random index within the range of posts.size(), to pick a random post from the multimap
    int randomIndex = rand() % posts.size();

    // Use the custom iterator to traverse to the randomly chosen index, linked list behavior
    Iterator it = begin();
    for (int i = 0; i < randomIndex; ++i) {
        ++it; // Move the iterator forward
    }

    // Access the userID and postContent
    const string& userID = it->first;
    const string& postContent = it->second;

    // Return the post content
    return postContent;
}

string ReadPosts::getPost(const string &userID) const {
    auto it = posts.find(userID);   // Use the multimap's find function to locate the first post for the userID

    if (it != posts.end()) {
        return it->second; // Return the post content
    }
    // Check if a post exists for the given userID

    // If no post is found, return an empty string or a suitable message
    return "No posts found for userID: " + userID;
}



// Constructor (of the multilap iterator)
ReadPosts::Iterator::Iterator(multimap<string, string>::const_iterator current, multimap<string, string>::const_iterator end)
    : current(current), end(end) {}


//  custom Dereference operator (*)
pair<const string, string>& ReadPosts::Iterator::operator*() {
    return const_cast<pair<const string, string>&>(*current); 
}


// custom Pointer-like access operator (->)
pair<const string, string>* ReadPosts::Iterator::operator->() {
    return &const_cast<pair<const string, string>&>(*current);
}


// Prefix increment operator (++it)
ReadPosts::Iterator& ReadPosts::Iterator::operator++() {
    if (current != end) {
        ++current;
    }
    return *this;
}

// Postfix increment operator (it++)     (this was done in DSA)
ReadPosts::Iterator ReadPosts::Iterator::operator++(int) {
    Iterator temp = *this;
    ++(*this);
    return temp;
}

// Equality operator (==)
bool ReadPosts::Iterator::operator==(const Iterator& other) const {
    return current == other.current;        
}

// Inequality operator (!=)
bool ReadPosts::Iterator::operator!=(const Iterator& other) const {
    return current != other.current;
}
// Return an iterator to the beginning of the posts multimap
ReadPosts::Iterator ReadPosts::begin() const {
    return Iterator(posts.begin(), posts.end());
}
//same thign but for the end
ReadPosts::Iterator ReadPosts::end() const {
    return Iterator(posts.end(), posts.end());
}



/////CHALLENGE ITERATOR BEHAVING LIKE A LIST USED IN THE DISPLAY METHOD
// Constructor
ReadPosts::ListIterator::ListIterator(list<string>::const_iterator current, list<string>::const_iterator end)
    : current(current), end(end) {}

// Dereference operator (*)
const string& ReadPosts::ListIterator::operator*() const {
    return *current;
}

const string* ReadPosts::ListIterator::operator->() const {
    return &(*current);
}

ReadPosts::ListIterator& ReadPosts::ListIterator::operator++() {
    ++current;
    return *this;
}

ReadPosts::ListIterator ReadPosts::ListIterator::operator++(int) {
    ListIterator temp = *this;
    ++current;
    return temp;
}

bool ReadPosts::ListIterator::operator==(const ListIterator& other) const {
    return current == other.current;
}

// Inequality operator (!=)
bool ReadPosts::ListIterator::operator!=(const ListIterator& other) const {
    return current != other.current;
}

// Begin method for userPostIDs list
ReadPosts::ListIterator ReadPosts::beginUserPosts() const {
    return ListIterator(userPostIDs.cbegin(), userPostIDs.cend());
}

// End method for userPostIDs list
ReadPosts::ListIterator ReadPosts::endUserPosts() const {
    return ListIterator(userPostIDs.cend(), userPostIDs.cend());
}