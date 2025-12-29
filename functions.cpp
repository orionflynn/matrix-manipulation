#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include "functions.h"
using namespace std;


// This function tries to open a file. 
// If successfull, return true
// If failed, return 0.
bool openFile(const char* filename, ifstream &file){

	file.open(filename);
	if (!file.is_open()) {
		return 0;
	}
	else {
		return true;
	}
}

// This function populates row and col variables,
// based on the first line of the input file
void get_size(string line, int &row, int &col){
	istringstream iss(line);
	iss >> row >> col;
	return;
}

void Create_matrix(ifstream &file, int**& matrix, int& row, int& col) {
	matrix = new int*[row];
	for (int i = 0; i < row; ++i) {
		matrix[i] = new int[col];
	}

	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < col; ++j) {
			int x;
			file >> x;
			matrix[i][j] = x;
			//cout << "put " << x << " into " << i << " " << j << endl;
		}
	}
	file.close();
	return;
}

int** Transpose(int** matrix, int& row, int& col) {
	int** matrix_transpose = new int*[col];
	for (int i = 0; i < col; ++i) {
		matrix_transpose[i] = new int[row];
	}

	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < col; ++j) {
			matrix_transpose[j][i] = matrix[i][j];
			//cout << "put " << matrix[i][j] << " into " << j << " " << i << endl;
		}
	}
	return matrix_transpose;
}

int** Trans_mult(int** matrix, int** matrix_transpose, int& row, int& col) {
	int** mult_res = new int*[row];
	for (int i = 0; i < row; ++i) {
		mult_res[i] = new int[row];
	}
	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < row; ++j) {
			mult_res[i][j] = 0;
			for (int k = 0; k < col; ++k) {
				mult_res[i][j] += matrix[i][k] * matrix_transpose[k][j];
			}
		}
	}
	return mult_res;
}

void writetoFile(int** matrix, int& row, int& col, const char* filename) {
	ofstream outFS;
	outFS.open(filename);
	if (!outFS.is_open()) {
		return;
	}
	outFS << row << ' ' << col << endl;
	for (int i = 0; i < row; ++i) {
		for (int j = 0; j < col; ++j) {
			outFS << matrix[i][j];
			if (j < col - 1) {
				outFS << ' ';
			}
		}
		outFS << endl;
	}
	outFS.close();
	return;
}

