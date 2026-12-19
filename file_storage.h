#ifndef FILE_STORAGE_H
#define FILE_STORAGE_H

#include <vector>
#include <string>
#include "student.h"

void saveToFile(const std::vector<Student> &students, const std::string &filename);
void loadFromFile(std::vector<Student> &students, const std::string &filename);

#endif