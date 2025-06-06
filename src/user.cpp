#include "../header/User.h"
#include <iostream>

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

void User::setUsername(string user_name){
	username = user_name;
}

string User::getUsername(){
	return username;
}

void User::AddMovie(const string& movieName, int listChoice){
//first find the movie
    Movie movieSearch = movieList.search(movieName);
    if (movieSearch.title == "") {
        cout << "Movie not in list" << endl;
        return;
    }
	switch (listChoice) {
        case 1:
            alreadyWatched.push_back(movieSearch);
            break;
        case 2:
            favorites.push_back(movieSearch);
            break;
        case 3:
            watchLater.push_back(movieSearch);
            break;
        default:
            cout << "Invalid list choice." << endl;
            break;
    }
}


void User::RemoveMovie(string name, int typeList) {

    vector<Movie>* selectedList = nullptr;
    switch(typeList) {
        case 1:
            selectedList = &alreadyWatched;
        break;
        
        case 2:
            selectedList = &favorites;
        break;

        case 3:
            selectedList = &watchLater;
        break;

        default:
          cout << "List type not found." << endl;
        return;
    }

    auto& list = *selectedList;
    auto it = remove_if(list.begin(), list.end(), [&](const Movie& m) {
        return m.title == name;
    });

    if(it != list.end()) {
        list.erase(it, list.end());
        switch(typeList) {
            case 1:
            cout << "Movie " << name << " was removed from Already Watched list." << endl;
            break;
            
            case 2:
            cout << "Movie " << name << " was removed from Favorites list." << endl;
            break;

            case 3:
            cout << "Movie " << name << " was removed from Watch Later list." << endl;
            break;
        }
    }
    else {
        cout << "Movie " << name << " was not found in this list." << endl;
    }
}


void User::DisplayList(int number) {
  vector<Movie> *list;
  if (number == 1) {
    list = &alreadyWatched;

    // sort the list by rating
    sort(list->begin(), list->end(), [](const Movie &a, const Movie &b) {
      return a.userRating > b.userRating;
    });
  } else if (number == 2) {
    list = &favorites;
  } else if (number == 3) {
    list = &watchLater;
  } else {
    std::cout << "Invalid list.\n";
    return;
  }
  if(number == 1){
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
    string title = username + "'s Watched List:";
	  int space = (42 - title.length()) / 2;
    cout << string(space, ' ') << title << endl;
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
  }else if(number == 2){
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
    string title = username + "'s Favorites List:";
	  int space = (42 - title.length()) / 2;
    cout << string(space, ' ') << title << endl;
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
  }else if(number == 3){
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
    string title = username + "'s Watch Later List:";
	  int space = (42 - title.length()) / 2;
    cout << string(space, ' ') << title << endl;
    cout << " - - - - - - - - - - - - - - - - -  - - - " << endl;
  }

  if (list->empty()) {
    cout << "Your watch list is empty. \n";
  }

  for (int i = 0; i < list->size(); ++i) {
    const Movie &m = list->at(i);
    cout << (i + 1) << ". " << list->at(i).title << " by "
         << list->at(i).director << "\n";

    // display users rating and reviews
    if (number == 1) {
      if (m.userRating != 0) {
        cout << "   Rating: " << m.userRating << "/5" << endl;
      }

      if (!m.review.empty()) {
        cout << "   Your Review: " << m.review << endl;
      }
      cout << endl;
    }
  }
}

// User rates movies they watched on a scale of 1-5
void User::rateMovie(const string &movie, double rating) {
  bool found = false;

  for (Movie &m : alreadyWatched) {
    if (m.title == movie) {
      m.userRating = rating;
      found = true;
      break;
    }
  }
  if (!found) {
    cout << "The mentioned movie isn't found in your watched list." << endl;
  }
  cout << "Your rating was added successfully!" << endl;
}
// Create a function that allows the user to leave a review for a movie that is
// in their watched list
void User::reviewMovie(const string &movie, const string &review) {
  bool found = false;
  for (Movie &m : alreadyWatched) {
    if (m.title == movie) {
      m.review = review;
      found = true;
      break;
    }
  }
  if (!found) {
    cout << "The Movie you have inputted wasn't found in your watched list."
         << endl;
    return;
  }
  cout << "Your review was added successfully!" << endl;
}

vector<Movie> &User::getWatchedList() { 
  return alreadyWatched; 
}

vector<Movie> &User::getFavoritesList(){
  return favorites;
}

const vector<Movie>& User::getFavorites() const { return favorites; }
const vector<Movie>& User::getWatchLater() const { return watchLater; }
const vector<Movie>& User::getAlreadyWatched() const { return alreadyWatched; }
