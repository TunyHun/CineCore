#pragma once

#include "CMovie.h"
#include "CMyArray.h"

CMovie* CreateMovieFromString(const CMyString& data);

void AddMovieFromString(CMyArray<CMovie*>& movies, const CMyString& data);

void ClearMovies(CMyArray<CMovie*>& movies);