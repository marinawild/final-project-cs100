
#include "../header/MovieList.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

MovieList::MovieList(const std::vector<Movie>& movies) {
    masterList = movies;
    tempList = movies;
}

MovieList::MovieList() {
            std::ifstream file("movie_dataset.csv");
            std::string line;

            if (!file.is_open()) {
                std::cerr << "Failed to open file.\n";
            }

            getline(file, line);

            int i = 0;
            while(getline(file, line) && i < 4600) {
                stringstream ss(line);
                string input;
                Movie movie;

                getline(ss, input, ',');
                if ( input.empty() ) {movie.id = 0;}
                else {movie.id = stoi(input);}

                getline(ss, movie.title, ',');
                getline(ss, movie.genre, ',');
                getline(ss, movie.language, ',');
                
                getline(ss, input, ',');
                if ( input.empty() ) {}
                else {movie.releaseDate = Date(input);}

                getline(ss, input, ',');
                if ( input.empty() ) {movie.runtime = 0;}
                else {movie.runtime = stoi(input);}
                
                getline(ss, input, ',');
                if ( input.empty() ) {movie.rating = 0.0;}
                else {movie.rating = stod(input);}

                getline(ss, input, ',');
                if ( input.empty() ) {movie.voteCount = 0;}
                else {movie.voteCount = stoi(input);}

                getline(ss, movie.cast, ',');
                getline(ss, movie.director, ',');

                masterList.push_back(movie);
                i++;
            }

            file.close();

            tempList = masterList;
        }

Movie MovieList::search(const string& title) {
    for (int i = 0; i < masterList.size(); i++) {
        if (masterList[i].title == title) {
            return masterList[i];
        }
    }
    Movie m;
    m.title = "";
    return m;
}

vector<Movie>& MovieList::getMovieList() {
    return masterList;
}

void MovieList::Print() {
    
    cout << left 
            << setw(70) <<  "Title" 
            << right
            << setw(50) << "Genre"
            << setw(6)  << "Lang"
            << setw(12) << "Release"
            << setw(8)  << "Runtime"
            << setw(8)  << fixed << setprecision(1) << "Rating"
            << setw(8)  << " " 
            << "Director" << endl;
    
    cout << "------------------------------------------------------------"
         << "------------------------------------------------------------"
         << "------------------------------------------------------------" << endl;
    
    int moviePrintCount = std::min(10, static_cast<int>(tempList.size()));
    for(int i = 0; i < moviePrintCount; i++) {
        cout << tempList[i].FormattedDetails() << endl;
    }
}

//combine rankedWatchedList and rankedFavoritesList into one function
void MovieList::rankedList(const string& username, vector<Movie>& movieLists, int listChoice){
    if(movieLists.empty()){
        cout << "There are no movies in this list." << endl;
        return;
    }

    RatingSort sort;
    sort.Sort(movieLists);

    if(listChoice == 1){
        cout << username << "'s Watched List: " << endl;
    }else if(listChoice == 2){
        cout << username << "'s Favorites List: " << endl;
    }

    for(int i=0; i < movieLists.size(); i++){
        cout << (i + 1) << ". " << movieLists[i].title << " by " << movieLists[i].director << endl;
        cout << "   Rating: " << movieLists[i].rating << "/10" << endl;
        cout << endl;
    }
}

void MovieList::Sort(const MovieSort& sortType) {
    sortType.Sort(tempList);
}

void MovieList::Filter(const MovieFilter& filterType, const string& filterInput) {
    filterType.Filter(tempList, filterInput);
}

void MovieList::Reset() {
    tempList = masterList;
}
