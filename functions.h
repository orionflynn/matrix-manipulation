#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <iostream>
#include <fstream>
using namespace std;

bool openFile(const char* filename, std::ifstream &file);

void get_size(string file, int &row, int &col);

void Create_matrix(ifstream &file, int**& matrix, int& row, int& col);

int** Transpose(int** matrix, int& row, int& col);

int** Trans_mult(int** matrix, int** matrix_transposed, int& row, int& col);

void writetoFile(int** matrix, int& row, int& col, const char* filename);

#endif  // FUNCTIONS_H
