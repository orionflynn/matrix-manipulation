#include <string>
#include <iostream>
#include <fstream>
#include "functions.h"
using namespace std;

int main(int argc, char* argv[]) {
	if (argc < 4 || argc > 4){
		cerr << "Usage: " << argv[0] << "<filename1> <filename2> <filename3>\n";
		return 1;
	}

	ifstream file;
	if(!openFile(argv[1], file))
		return 1;	

	string line;
	int row = 0, col = 0;
	getline(file, line);
	get_size(line, row, col);
	
	int** matrix;
	Create_matrix(file, matrix, row, col);

	int** matrix_transpose;
	matrix_transpose = Transpose(matrix, row, col);
	
	writetoFile(matrix_transpose, col, row, argv[2]);
	
	int** mult_res;
	mult_res = Trans_mult(matrix, matrix_transpose, row, col);

	writetoFile(mult_res, row, row, argv[3]);
	


	for (int i = 0; i < row; ++i) {
		delete[] matrix[i];
	}
	delete[] matrix;

	for (int i = 0; i < col; ++i) {
		delete[] matrix_transpose[i];
	}
	delete[] matrix_transpose;

	for (int i = 0; i < row; ++i) {
		delete[] mult_res[i];
	}
	delete[] mult_res;

	return 0;
}

