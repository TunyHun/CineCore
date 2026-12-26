#pragma once
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <filesystem>

#include "CMyArray.h"
#include "CMyString.h"
#include "ISerializable.h"

bool ReadLine(std::istream& in, CMyString& line);

void WriteLine(std::ostream& out, const CMyString& line);

const ISerializable& AsSerializable(const ISerializable& item);

const ISerializable& AsSerializable(const ISerializable* item);

template<typename T>
void SaveRecords(
    const std::filesystem::path& filePath,
    const CMyArray<T>& items
)
{
    std::ofstream file(
        filePath,
        std::ios::out |
        std::ios::trunc |
        std::ios::binary
    );

    if (!file.is_open()) {
        throw std::runtime_error("Cannot Open Output File");
    }

    for (int i = 0; i < items.GetSize(); i++) {

        const ISerializable& item = AsSerializable(items[i]);

        WriteLine(file, item.ToFileString());
    }

    file.close();

    if (!file) {
        throw std::runtime_error("Cannot Save File");
    }
}

template<typename T>
void LoadRecords(const char* filePath, CMyArray<T>& items) {
    std::ifstream file(
        filePath,
        std::ios::in | std::ios::binary
    );

    if (!file.is_open()) {
        throw std::runtime_error("Cannot Open Input File");
    }

    CMyString line;

    while (ReadLine(file, line)) {
        if (line.Trim().Length() == 0) {
            throw std::invalid_argument("Empty Record");
        }

        T item;
        item.FromFileString(line);
        items.PushBack(item);
    }
}

template<typename T>
void LoadRecords(
    const char* filePath,
    CMyArray<T*>& items,
    T* (*factory)(const CMyString&)
)
{
    if (factory == nullptr) {
        throw std::invalid_argument("Invalid Factory Function");
    }

    std::ifstream file(
        filePath,
        std::ios::in | std::ios::binary
    );

    if (!file.is_open()) {
        throw std::runtime_error("Cannot Open Input File");
    }

    CMyString line;

    while (ReadLine(file, line)) {
        if (line.Trim().Length() == 0) {
            throw std::invalid_argument("Empty Record");
        }

        T* item = factory(line);

        if (item == nullptr) {
            throw std::logic_error("Factory Returned Null Pointer");
        }

        try {
            items.PushBack(item);
        }
        catch (...) {
            delete item;
            throw;
        }

    }
}