//
// Created by sk8er on 10/13/2026.
//

#ifndef INC_20_QUESTIONS_FILESYSTEM_H
#define INC_20_QUESTIONS_FILESYSTEM_H

#include <fstream>
#include <string>
#include <vector>

class FileSystem {
    static std::string readLine(std::ifstream &inFile);

    std::vector<std::string> _lines;

public:
    FileSystem() = default;

    std::vector<std::string> readAllLines(std::ifstream &inFile);
};

#endif //INC_20_QUESTIONS_FILESYSTEM_H
