//#include "movie.hpp" //whatever the movie name is 
#ifndef USER_HPP
#define USER_HPP
#include <vector>
#include <string>
using namespace std;

class User{
	private:
		//vector<Movie> alreadyWatched;
		//vector<Movie> watchLater;
		//vector<Movie> favorites;	//user list of favorites
		void set_username(string user){ username = user;}
	public:
		User() : username("") {}
		User(string user): username(user) {};

		string get_username(){return username;}
		string username;
		//void AddMovie(Movie, int);	//add movie to a list
		//void RemoveMovie(Movie, int);	//remove movie from a list
		string DisplayList(int);	//displays a specific list based on integer passed
};

#endif
