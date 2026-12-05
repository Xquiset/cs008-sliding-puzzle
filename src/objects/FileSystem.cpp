//
// Created by sk8er on 10/18/2026.
//

#include "FileSystem.h"

#include <cassert>
#include <vector>

std::string FileSystem::readLine(std::ifstream &inFile) {
    // Ensure we're provided an open an operational file
    assert(inFile.is_open());

    if (std::string line; std::getline(inFile, line)) {
        return line;
    }

    return "";
}

std::vector<std::string> FileSystem::readAllLines(std::ifstream &inFile) {
    _lines.clear();

    std::string line;
    while (inFile.is_open() && !inFile.eof()) {
        _lines.push_back(readLine(inFile));
    }

    return _lines;
}
