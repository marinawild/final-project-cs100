#include <gtest/gtest.h>
#include "../header/Movie.h"
#include "../header/MovieSort.h"
#include "../header/MovieList.h"
#include "../header/MovieManager.h"
#include "../header/User.h"
#include "../header/Date.h"
#include "../header/Recommendation.h"

#include <algorithm>
#include <iostream>
#include <sstream>

using namespace std;


TEST(MovieListTests, search){
	MovieList movieList;
	Movie movieSearch = movieList.search("Tangled");
	EXPECT_EQ(movieSearch.title, "Tangled");
}

TEST(MovieListTests, searchMovieThatDoesNotExist){
	MovieList movieList;
	Movie movieSearch = movieList.search("Sinners");
	EXPECT_EQ(movieSearch.title, "");
}

TEST(MovieListTests, searchMovieThatTitleisLong){
	MovieList movieList;
	Movie movieSearch = movieList.search("The Chronicles of Narnia: The Voyage of the Dawn Treader");
	EXPECT_EQ(movieSearch.title, "The Chronicles of Narnia: The Voyage of the Dawn Treader");
}

TEST(UsernameTests, testSetUser){
	MovieList movies;
	User user("Marina", movies);
	EXPECT_EQ(user.getUsername(), "Marina");
}

TEST(UsernameTests, testUserWithNumbers){
	MovieList movies;
	User user("Samantha100", movies);
	EXPECT_EQ(user.getUsername(), "Samantha100");
}

TEST(RemoveMovieTests, testEmptyList) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    user.RemoveMovie("Avatar", 1);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("was not found"), std::string::npos);
}

TEST(RemoveMovieTests, removeMovieNotInTheList) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie = "Inception";
    user.AddMovie(movie, 1);
    user.RemoveMovie("Avatar", 1);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("was not found"), std::string::npos);
}

TEST(RemoveMovieTests, removeMovieNotInTheListLong) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie1 = "Inception";
    user.AddMovie(movie1, 1);
    movie1 = "Avatar";
    user.AddMovie(movie1, 1);
    movie1 = "Titanic";
    user.AddMovie(movie1, 1);
    user.RemoveMovie("Gladiator", 1);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("was not found"), std::string::npos);
}

TEST(RemoveMovieTests, removeMovieWrongTypeList) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie = "Inception";
    user.AddMovie(movie, 1);
    user.RemoveMovie("Avatar", 0);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("List type not found."), std::string::npos);
}

TEST(RemoveMovieTests, removeFromAlreadyWatched) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie1 = "Inception";
    user.AddMovie(movie1, 1);
    movie1 = "Avatar";
    user.AddMovie(movie1, 1);
    movie1 = "Titanic";
    user.AddMovie(movie1, 1);
    user.RemoveMovie("Avatar", 1);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("Movie Avatar was removed from Already Watched list."), std::string::npos);
}

TEST(RemoveMovieTests, removeFromFavorites) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie1 = "Inception";
    user.AddMovie(movie1, 2);
    movie1 = "Avatar";
    user.AddMovie(movie1, 2);
    movie1 = "Titanic";
    user.AddMovie(movie1, 2);
    user.RemoveMovie("Inception", 2);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("Movie Inception was removed from Favorites list."), std::string::npos);
}

TEST(RemoveMovieTests, removeFromWatchLater) {
    MovieList movies;
    User user("avasi015", movies);
    testing::internal::CaptureStdout();
    string movie1 = "Inception";
    user.AddMovie(movie1, 3);
    movie1 = "Avatar";
    user.AddMovie(movie1, 3);
    movie1 = "Titanic";
    user.AddMovie(movie1, 3);
    user.RemoveMovie("Titanic", 3);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("Movie Titanic was removed from Watch Later list."), std::string::npos);
}

// Rate movie test case
TEST(UserTest, RatingMovie) {
  MovieList movieList;
  User user("Test", movieList);

  user.AddMovie("Tangled", 1);
  user.AddMovie("Avatar", 1);
  user.AddMovie("King Kong", 1);
  user.AddMovie("Toy Story 3", 1);

  user.rateMovie("Tangled", 5);
  user.rateMovie("Avatar", 4);
  user.rateMovie("King Kong", 2);
  user.rateMovie("Toy Story 3", 3);

  const auto &watched = user.getWatchedList();
  ASSERT_EQ(watched.size(), 4);

  EXPECT_DOUBLE_EQ(watched[0].userRating, 5);
  EXPECT_DOUBLE_EQ(watched[1].userRating, 4);
  EXPECT_DOUBLE_EQ(watched[2].userRating, 2);
  EXPECT_DOUBLE_EQ(watched[3].userRating, 3);
}

TEST(UserTest, SortMovieRating) {
  MovieList movieList;
  User user("Test", movieList);

  user.AddMovie("Tangled", 1);
  user.AddMovie("Avatar", 1);
  user.AddMovie("King Kong", 1);
  user.AddMovie("Toy Story 3", 1);

  user.rateMovie("Tangled", 5);
  user.rateMovie("Avatar", 4);
  user.rateMovie("King Kong", 2);
  user.rateMovie("Toy Story 3", 3);

  user.DisplayList(1);

  const auto &watched = user.getWatchedList();
  ASSERT_EQ(watched.size(), 4);

  EXPECT_EQ(watched[0].title, "Tangled");
  EXPECT_EQ(watched[1].title, "Avatar");
  EXPECT_EQ(watched[2].title, "Toy Story 3");
  EXPECT_EQ(watched[3].title, "King Kong");
}

TEST(UserTest, RatingMovieNotWatched) {
  MovieList movieList;
  User user("Test", movieList);

  user.rateMovie("Unkown Movie", 4);

  const auto &watched = user.getWatchedList();
  ASSERT_EQ(watched.size(), 0);
}

// Review movie test case
TEST(UserTest, ReviewingMovie) {
  MovieList movieList;
  User user("Test", movieList);

  user.AddMovie("Tangled", 1);
  user.AddMovie("Avatar", 1);
  user.AddMovie("King Kong", 1);
  user.AddMovie("Toy Story 3", 1);

  user.reviewMovie("Tangled", "Beautiful and Interesting.");
  user.reviewMovie("Avatar", "It was interesting.");
  user.reviewMovie("King Kong", "Not the best.");
  user.reviewMovie("Toy Story 3", "Didn't need another sequel.");

  const auto &watched = user.getWatchedList();
  ASSERT_EQ(watched.size(), 4);

  EXPECT_EQ(watched[0].review, "Beautiful and Interesting.");
  EXPECT_EQ(watched[1].review, "It was interesting.");
  EXPECT_EQ(watched[2].review, "Not the best.");
  EXPECT_EQ(watched[3].review, "Didn't need another sequel.");
}

TEST(UserTest, UpdateReview) {
  MovieList movieList;
  User user("Test", movieList);

  user.AddMovie("Tangled", 1);

  user.reviewMovie("Tangled", "Beautiful and Interesting.");
  user.reviewMovie("Tangled", "More Amazing the second time.");

  const auto &watched = user.getWatchedList();
  ASSERT_EQ(watched.size(), 1);

  EXPECT_EQ(watched[0].review, "More Amazing the second time.");
}

TEST(UserTest, ReviewingUnkownMovie) {
  MovieList movieList;
  User user("Test", movieList);

  user.reviewMovie("Unkown Movie", "We don't know the movie");

  const auto &watched = user.getWatchedList();
  ASSERT_TRUE(watched.empty());
}
TEST(AddMovieTests, AddMovieToFavorites){
	MovieList movies;
	User user("Samantha100", movies);
	string movieName = "Tangled";
	user.AddMovie(movieName, 2);

	EXPECT_EQ(user.getFavorites().size(), 1);
	EXPECT_EQ(user.getFavorites()[0].title, "Tangled");
}
TEST(AddMovieTests, AddMovieToWatchLater){
	MovieList movies;
	User user("Samantha100", movies);
	string movieName = "Tangled";
	user.AddMovie(movieName, 2);

	EXPECT_EQ(user.getFavorites().size(), 1);
	EXPECT_EQ(user.getFavorites()[0].title, "Tangled");
}
TEST(AddMovieTests, AddMovieToWatchedList){
	MovieList movies;
	User user("Samantha100", movies);
	string movieName = "Tangled";
	user.AddMovie(movieName, 2);

	EXPECT_EQ(user.getFavorites().size(), 1);
	EXPECT_EQ(user.getFavorites()[0].title, "Tangled");
}

TEST(AddMovieTests, AddMovieThatDoesntExist){
	  MovieList movies;
	  User user("Samantha100", movies);
	  string badMovieName = "Sinners";

    user.AddMovie(badMovieName, 1);
    user.AddMovie(badMovieName, 2);
    user.AddMovie(badMovieName, 3);

    EXPECT_EQ(user.getFavorites().size(), 0);
    EXPECT_EQ(user.getWatchLater().size(), 0);
    EXPECT_EQ(user.getAlreadyWatched().size(), 0);
}

TEST(AddMovieTests, AddMovieWithLongTitle){
	  MovieList movies;
	  User user("Samantha100", movies);
	  string longMovieName = "Pirates of the Caribbean: Dead Man's Chest";

    user.AddMovie(longMovieName, 1);
    user.AddMovie(longMovieName, 2);
    user.AddMovie(longMovieName, 3);

    EXPECT_EQ(user.getFavorites().size(), 1);
    EXPECT_EQ(user.getWatchLater().size(), 1);
    EXPECT_EQ(user.getAlreadyWatched().size(), 1);
	  EXPECT_EQ(user.getFavorites()[0].title, "Pirates of the Caribbean: Dead Man's Chest");
	  EXPECT_EQ(user.getWatchLater()[0].title, "Pirates of the Caribbean: Dead Man's Chest");
	  EXPECT_EQ(user.getAlreadyWatched()[0].title, "Pirates of the Caribbean: Dead Man's Chest");
}
TEST(AddMovieTests, AddMultipleMovies){
	  MovieList movies;
	  User user("Samantha100", movies);
	  string movie1 = "Pirates of the Caribbean: Dead Man's Chest";
	  string movie2 = "Skyfall";
	  string movie3 = "Toy Story 3";

    user.AddMovie(movie1, 1);
    user.AddMovie(movie1, 2);
    user.AddMovie(movie1, 3);
	  user.AddMovie(movie2, 1);
    user.AddMovie(movie2, 2);
    user.AddMovie(movie2, 3);
	  user.AddMovie(movie3, 1);
    user.AddMovie(movie3, 2);
    user.AddMovie(movie3, 3);

    EXPECT_EQ(user.getFavorites().size(), 3);
    EXPECT_EQ(user.getWatchLater().size(), 3);
    EXPECT_EQ(user.getAlreadyWatched().size(), 3);
}
// TEST(MovieManagerTests, ResetCopiesMovieListToTempList) {
//     Movie m;
//     m.title = "Interstellar";
//     m.director = "Christopher Nolan";

//     std::vector<Movie> movieVec = { m };
//     MovieList movies(movieVec); 
//     MovieManager manager(movies);
//     manager.Reset();  
// 	vector<Movie> temp = manager.getTempList();
	//ASSERT_EQ(temp.size(), 1);
//    EXPECT_EQ(temp[0].title, "Interstellar");
 //   EXPECT_EQ(temp[0].director, "Christopher Nolan");
//}

TEST(getMovieListTests, getFullDataset) {
    MovieList list;
    EXPECT_FALSE(list.getMovieList().empty());
}

TEST(getMovieListTests, getEmptyList) {
    MovieList list;
    list.getMovieList().clear();
    EXPECT_TRUE(list.getMovieList().empty());
}

TEST(getMovieTests, containsSpecificMovie) {
    MovieList list;
    auto& movies = list.getMovieList();
    bool found = false;
    for (const auto& m : movies) {
        if (m.title == "Inception") {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found);
}


TEST(RecommendationTests, recommendationForMovieNotInList) {
    MovieList list;
    Recommendation rec(list);

    testing::internal::CaptureStdout();
    vector<Movie> results = rec.getRecommendation("Sinners");
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(results.empty());
    EXPECT_NE(output.find("Movie not found."), std::string::npos);
}

TEST(RecommendationTests, recommendationWithNoMatches) {
    MovieList list;
    list.getMovieList().clear();

    
    for (int i = 0; i < 3; ++i) {
        Movie unrelated;
        unrelated.title = "OtherMovie" + std::to_string(i);
        unrelated.genre = "Comedy";
        unrelated.cast = "Leonardo Di Caprio";
        unrelated.director = "Martin Scorcese";
        list.getMovieList().push_back(unrelated);
    }

    Recommendation rec(list);
    Movie notmatched;
    notmatched.title = "Avatar";
    notmatched.genre = "Action";
    notmatched.cast = "Zoe Saldana";
    notmatched.director = "James Cameron";
    list.getMovieList().push_back(notmatched);
    vector<Movie> results = rec.getRecommendation("Avatar");

     EXPECT_TRUE(results.empty());
}

TEST(RecommendationTests, recommendationWithSharedGenre) {

    MovieList list;
    Recommendation rec(list);

    Movie base;
    base.title = "The Matrix";
    base.genre = "Scince Fiction";
    base.cast = "Keanu Reeves";
    base.director = "Wachowski";
    list.getMovieList().push_back(base);


    std::vector<Movie> results = rec.getRecommendation("The Matrix");

    EXPECT_FALSE(results.empty());
    for(int i = 0; i < 10; i++) {
        EXPECT_NE(results[i].genre.find("Science Fiction"), std::string::npos);
    }
}

TEST(RecommendationTests, recommendationWithSharedDirector) {

    MovieList list;
    Recommendation rec(list);

    Movie base;
    base.title = "Avatar";
    base.genre = "Action";
    base.cast = "Zoe Saldana";
    base.director = "James Cameron";
    list.getMovieList().push_back(base);


    std::vector<Movie> results = rec.getRecommendation("Avatar");

    EXPECT_FALSE(results.empty());
    for(int i = 0; i < 10; i++) {
        EXPECT_TRUE(results[i].director.find("Cameron") != std::string::npos ||
            results[i].genre.find("Action") != std::string::npos);
    }
}

TEST(RecommendationTests, recommendationWithSharedActor) {

    MovieList list;
    Recommendation rec(list);

    Movie base;
    base.title = "Titanic";
    base.genre = "Romance";
    base.cast = "Leonardo Di Caprio";
    base.director = "James Cameron";
    list.getMovieList().push_back(base);


    std::vector<Movie> results = rec.getRecommendation("Titanic");

    EXPECT_FALSE(results.empty());
    for(int i = 0; i < 10; i++) {
        EXPECT_TRUE(results[i].cast.find("Di Caprio") != std::string::npos ||
            results[i].genre.find("Romance") != std::string::npos || results[i].director.find("Cameron") != std::string::npos);
    }
}


TEST(RecommendationTests, recommendationsSortedByDirector) {
    MovieList list;
    list.getMovieList().clear();

    Movie base;
    base.title = "Interstellar";
    base.genre = "Scince Fiction";
    base.cast = "Matthew McConaughey";
    base.director = "Christopher Nolan";
    list.getMovieList().push_back(base);

    std::vector<std::string> directors = {
        "Zack Snyder", "David Fincher", "Alfonso Cuarón", "Stanley Kubrick", "Ridley Scott"
    };

    for (int i = 0; i < directors.size(); ++i) {
        Movie rec;
        rec.title = "Movie" + std::to_string(i);
        rec.genre = "Scince Fiction";
        rec.cast = "Someone Else";
        rec.director = directors[i];
        list.getMovieList().push_back(rec);
    }

    Recommendation rec(list);
    std::vector<Movie> results = rec.getRecommendation("Interstellar");

    for (size_t i = 1; i < results.size(); ++i) {
        EXPECT_LE(results[i - 1].director, results[i].director);
    }
}
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// 	ASSERT_EQ(temp.size(), 1);
//     EXPECT_EQ(temp[0].title, "Interstellar");
//     EXPECT_EQ(temp[0].director, "Christopher Nolan");
// }

