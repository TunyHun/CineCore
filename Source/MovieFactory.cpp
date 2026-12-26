#include "MovieFactory.h"
#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CMyArray.h"
#include <stdexcept>

CMovie* CreateMovieFromString(const CMyString& data)
{
    if (data.Trim().Length() == 0) {
        throw std::invalid_argument("Empty Movie Data");
    }

    CMyArray<CMyString> fields = data.Split('|');

    CMovie* pMovie = nullptr;

    if (fields[0] == "2D") {
        pMovie = new C2DMovie();
    }
    else if (fields[0] == "3D") {
        pMovie = new C3DMovie();
    }
    else {
        throw std::invalid_argument("Unknown Movie Format");
    }

    try {
        pMovie->FromFileString(data);
    }
    catch (...) {
        delete pMovie;
        throw;
    }

    return pMovie;
}

void AddMovieFromString(CMyArray<CMovie*>& movies, const CMyString& data)
{
    CMovie* pMovie = CreateMovieFromString(data);

    try {
        movies.PushBack(pMovie);
    }
    catch (...) {
        delete pMovie;
        throw;
    }
}

void ClearMovies(CMyArray<CMovie*>& movies)
{
    for (int i = 0; i < movies.GetSize(); i++) {
        delete movies[i];
        movies[i] = nullptr;
    }

    movies.Clear();
}