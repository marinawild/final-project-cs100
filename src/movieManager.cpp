#include "../header/MovieManager.h"
#include "../header/Recommendation.h"
#include <iostream>
#include <algorithm>
using namespace std;

void MovieManager::MainMenu(User &user, MovieList &movies){
    int selection = 0;
	string title = user.getUsername() + "'s MOVIE RECOMMENDER";
	int space = (42 - title.length()) / 2;
    while (selection != 7) {
        cout << "------------------------------------------" << endl;
        cout << string(space, ' ') << title << endl;
        cout << "------------------------------------------" << endl;
        cout << "    1. Filter Movies" << endl;
        cout << "    2. Sort Movies" << endl;
        cout << "    3. Get Recommendations" << endl;
        cout << "    4. Watch Later List" << endl;
        cout << "    5. Watched List" << endl;
        cout << "    6. Favorites " << endl;
        cout << "    7. Quit Program" << endl;
		cout << endl;
        cout << "Enter a number: ";
        cin >> selection;
        cin.ignore();
        cout << endl;
        switch (selection) {
            case 1:
                FilterMenu();
                break;
            case 2:
                SortMenu(movies);
                break;
            case 3:
                RecommendationMenu(user);
                break;
            case 4:
                WatchLaterMenu(user);
                break;
            case 5:
                WatchedMenu(user, movies);
                break;
            case 6:
                FavoritesMenu(user, movies);
                break;
            case 7:
                cout << "Thank you for using our Movie Recommender! Quitting Program... " << endl;
                break;
            default:
                cout << "Invalid entry, please try again..." << endl;
                break;
        }
    }
}

void MovieManager::FilterMenu(){
  char choice = 'z';
	while(choice != 'f'){
	  	cout << "---------------------" << endl;
	  	cout << "    MOVIE FILTER    " << endl;
	  	cout << "---------------------" << endl;
		cout << endl;
		cout << "Choose a Filter: " << endl;
		cout << "  [a] Title " << endl;
		cout << "  [b] Genre" << endl;
		cout << "  [c] Language" << endl;
		cout << "  [d] Director" << endl;
		cout << "  [e] Cast" << endl;
		cout << "  [f] Back to Main Menu" << endl;
		cout << endl;
		cout << "Enter a selection: ";
		cin >> choice;
		cin.ignore();
					//user.SortBy(choice);
		int category;
		if(choice == 'a') 	   category = TITLE;
		else if(choice == 'b') category = GENRE;
		else if(choice == 'c') category = LANGUAGE;
	  	else if(choice == 'd') category = DIRECTOR;
		else if(choice == 'e') category = CAST;
		else if(choice == 'f') break;
		else {
			cout << "Invalid entry, please try again" << endl;
			break;
		}

		string filter;
		cout << "Based on filter choice, enter value to filter by: ";
		getline(cin, filter);
		cout << endl;
		
		Filter(category, filter);
		movieList.Print();
		cout << endl;
  }

  movieList.Reset();
}

void MovieManager::SortMenu(MovieList &movies){
	char choice = 'z';
		while(choice != 'g'){
			cout << "---------------------------" << endl;
			cout << "      SORT MOVIES BY      " << endl;
			cout << "---------------------------" << endl;
			cout << "   [a] Title" << endl;
			cout << "   [b] Genre" << endl;
			cout << "   [c] Language" << endl;
			cout << "   [d] Release Date" << endl;
			cout << "   [e] Runtime " << endl;
			cout << "   [f] Rating" << endl;
			cout << "   [g] Director" << endl;
			cout << "   [h] Back to Main Menu" << endl;
			cout << endl;
			cout << "Make a selection: ";
			cin >> choice;
			
			int category;
			if(choice == 'a') 	   category = TITLE;
			else if(choice == 'b') category = GENRE;
			else if(choice == 'c') category = LANGUAGE;
			else if(choice == 'd') category = RELEASE_DATE;
			else if(choice == 'e') category = RUNTIME;
			else if(choice == 'f') category = RATING;
			else if(choice == 'g') category = DIRECTOR;
			else if(choice == 'f') break;
			else {
			cout << "Invalid entry, please try again" << endl;
			break;
			}

			Sort(category);
			movieList.Print();
			cout << endl;
	}
	
	movieList.Reset();
}

void MovieManager::RecommendationMenu(User &user){
        int reSelection = 1;
        string movie;
		string title = user.getUsername() + "'s Recommendations ***";
	    int space = (38 - title.length()) / 2;
	while(reSelection != 2){
		cout << "-----------------------------------------" << endl;
		cout << "          MOVIE RECOMMENDATIONS " << endl;
		cout << "-----------------------------------------" << endl;
		cout << endl;
		cout << "Please enter Movie Name to receive tailored";
		cout << " recommendations just for you: ";
					
					//cin.ignore();
		getline(cin, movie);
		Recommendation rec(movieList);
		vector<Movie> recs = rec.getRecommendation(movie);
		cout << endl;
		cout << "------------------------------------------" << endl;
		cout << string(space, ' ') << "*** " << title << endl;
		cout << "------------------------------------------" << endl;
		if (recs.empty()) {
          		cout << "No recommendations found." << endl;
        	} else {
          		for (size_t i = 0; i < recs.size(); i++) {
            		cout << (i + 1) << ". " << recs[i].title << " by " << recs[i].director << endl;
         		}
        	}
		cout << endl;
		cout << "Enter 1 for more recommendations or 2 to go back to Main Menu: ";
		cin >> reSelection;
		cin.ignore();
	}
}
void MovieManager::WatchLaterMenu(User &user){
        char choice = 'z';
		string title = user.getUsername() + "'s WATCH LATER LIST";
	    int space = (42 - title.length()) / 2;
        while(choice != 'd'){
		cout << "------------------------------------------" << endl;
		cout << string(space, ' ') << title << endl;
		cout << "------------------------------------------" << endl;
		cout << endl;
		cout << "   [a] View Watchlist" << endl;
		cout << "   [b] Add Movie to Watchlist" << endl;
		cout << "   [c] Remove Movie from Watchlist" << endl;
		cout << "   [d] Back to Main Menu" << endl;
		cout << endl;
		cout << "Make a selection: ";
		cin >> choice;
		cin.ignore();
		cout << endl;
		string movieName;
		switch(choice){
			case 'a':
				user.DisplayList(3);
				cout << endl;
				break;
			case 'b':
				cout << "Enter the name of the Movie you'd like to add: ";
				getline(cin, movieName);
				user.AddMovie(movieName, 3);
				cout << endl;
				break;
			case 'c':
				cout << "Enter the name of the Movie you'd like to remove: ";
				getline(cin, movieName);
				user.RemoveMovie(movieName, 3);
				break;
			case 'd':
				break;
				}
        }
}
void MovieManager::WatchedMenu(User &user, MovieList &movies){
      char choice = 'z';
	  string title = user.getUsername() + "'s WATCHED LIST";
	    int space = (42 - title.length()) / 2;
      while(choice != 'e'){
		cout << "------------------------------------------" << endl;
		cout << string(space, ' ') << title << endl;
		cout << "------------------------------------------" << endl;
		cout << "   [a] View your Watched List" << endl;
		cout << "   [b] Add Movie to Watched List" << endl;
		cout << "   [c] Remove Movie from Watched List" << endl;
		cout << "   [d] Rank Watched Movies by rating " << endl;
		cout << "   [e] Back to Main Menu " << endl;
		cout << endl;
		cout << "Make a selection: ";
		cin >> choice;
		cout << endl;
				
		string movieName;
		string review;
		vector<Movie> watchedList = user.getWatchedList();
		switch(choice){
			case 'a':
				user.DisplayList(1);
				cout << endl;
				break;
			case 'b':
				cout << "Enter the name of the Movie you'd like to add: ";
				cin.ignore();
				getline(cin, movieName);
				user.AddMovie(movieName, 1);
				cout << endl;

				//add rating to the movie
              			cout << "Please enter the rating you would like to give the movie(1-5): ";
                		double rating;
                		cin >> rating;
                		user.rateMovie(movieName, rating);
                		cout << endl;

                		//add review to the movie
                		cout << "Please enter the review you would like to give the movie: ";
                		cin.ignore();
                		getline(cin, review);
                		user.reviewMovie(movieName, review);
                		cout << endl;

                		cout << "Movie added to your watched list successfully!";
                		cout << endl;

				cout << endl;
				break;
			case 'c':
				cout << "Enter the name of the Movie you'd like to remove: ";
				cin.ignore();
				getline(cin, movieName);
				user.RemoveMovie(movieName, 1);
				break;
			case 'd':
				movies.rankedList(user.getUsername(), user.getWatchedList(), 1);
				break;
			case 'e':
				break;
			default:
				cout << "Invalid Entry, Please Try Again" << endl;
				break;
		}
  }
}
void MovieManager::FavoritesMenu(User &user, MovieList &movies){
	char choice = 'z';
	string title = user.getUsername() + "'s FAVORITES";
    int space = (42 - title.length()) / 2;
	while(choice != 'e'){
		cout << "------------------------------------------" << endl;
		cout << string(space, ' ') << title << endl;
		cout << "------------------------------------------" << endl;
		cout << "   [a] View your Favorites" << endl;
		cout << "   [b] Add Movie to Favorites" << endl;
		cout << "   [c] Remove Movie from Favorites" << endl;
		cout << "   [d] Rank Favorite Movies by rating" << endl;
		cout << "   [e] Back to Main Menu " << endl;
		cout << endl;
		cout << "Make a selection: ";
		cin >> choice;
		cin.ignore();
		cout << endl;
					
		string movieName;
		switch(choice){
			case 'a':
				user.DisplayList(2);
				cout << endl;
				break;
			case 'b':
				cout << "Enter the name of the Movie you'd like to add: ";
				getline(cin, movieName);
				user.AddMovie(movieName, 2);
				cout << endl;
				break;
			case 'c':
				cout << "Enter the name of the Movie you'd like to remove: ";
				getline(cin, movieName);
				user.RemoveMovie(movieName, 2);
				break;
			case 'd':
				movies.rankedList(user.getUsername(), user.getFavoritesList(), 2);
				break;
			case 'e':
				break;
			default:
				cout << "Invalid Entry, Please Try Again" << endl;
				break;
		}
	}
}

// void MovieManager::Reset() {
//     tempList = movieList.getMovieList();
// }

// void MovieManager::Print() {
//      for(int i = 0; i < 10; i++) {
//                 cout << (i+1) << ". " << tempList[i].title << " by " << tempList[i].director << endl;
//             }
// }

void MovieManager::Filter(int category, string& filterInput) {
	switch(category) {
		case TITLE:
			movieList.Filter(TitleFilter(), filterInput);
			break;
		case GENRE:
			movieList.Filter(GenreFilter(), filterInput);
			break;
		case LANGUAGE:
			movieList.Filter(LanguageFilter(), filterInput);
			break;
		case DIRECTOR:
			movieList.Filter(DirectorFilter(), filterInput);
			break;
		case CAST:
			movieList.Filter(CastFilter(), filterInput);
			break;
		default:
			break;
	}
}

void MovieManager::Sort(int category) {
	switch(category) {
		case TITLE:
			movieList.Sort(TitleSort());
			break;
		case GENRE:
			movieList.Sort(GenreSort());
			break;
		case LANGUAGE:
			movieList.Sort(LanguageSort());
			break;
		case RELEASE_DATE:
			movieList.Sort(ReleaseDateSort());
			break;
		case RUNTIME:
            movieList.Sort(RuntimeSort());
            break;
        case RATING:
            movieList.Sort(RatingSort());
            break;
		case DIRECTOR:
			movieList.Sort(DirectorSort());
			break;
		default:
			break;
	}
}
