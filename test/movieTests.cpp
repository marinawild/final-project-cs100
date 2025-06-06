#include <gtest/gtest.h>
#include "../header/MovieList.h"

TEST(MovieTest, FormattedDetailsOutputCorrect) {
    Movie movie;
    movie.title = "Inception";
    movie.genre = "Science Fiction";
    movie.language = "en";
    movie.releaseDate = "7/16/2010";
    movie.runtime = 148;
    movie.rating = 8.8;
    movie.director = "Christopher Nolan";

    string formatted = movie.FormattedDetails();

    std::stringstream expectedSS;
    expectedSS << std::left
               << std::setw(70) << "Inception"
               << std::right
               << std::setw(50) << "Science Fiction"
               << std::setw(6)  << "en"
               << std::setw(12) << "7/16/2010"
               << std::setw(8)  << 148
               << std::setw(8)  << std::fixed << std::setprecision(1) << 8.8
               << std::setw(8)  << " "
               << "Christopher Nolan";

    std::string expected = expectedSS.str();

    EXPECT_EQ(formatted, expected);
}

