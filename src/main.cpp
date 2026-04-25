#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm> 

using namespace std;

// Requirement A: Clamping function
int clamp(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return value;
}

int main(int argc, char* argv[]) {
    // FIX 1: Ensure all 4 arguments are present
    if (argc < 5) {
        cout << "Usage: ./denoise <input.txt> <output.txt> <filter> <iterations>" << endl;
        return 1;
    }

    string inputFileName = argv[1];
    string outputFileName = argv[2];
    string filterType = argv[3];
    int iterations = stoi(argv[4]);

    ifstream inputFile(inputFileName);
    if (!inputFile.is_open()) {
        cout << "ERROR: could not open file " << inputFileName << endl;
        return 1;
    }

    int rows, cols;
    inputFile >> rows >> cols;
    vector<vector<int>> image(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            inputFile >> image[i][j];
        }
    }
    inputFile.close();

    for (int k = 0; k < iterations; k++) {
        vector<vector<int>> tempOutput = image;

        for (int i = 1; i < rows - 1; i++) {
            for (int j = 1; j < cols - 1; j++) {
                
                if (filterType == "mean") {
                    int sum = 0;
                    for (int rd = -1; rd <= 1; rd++) {
                        for (int cd = -1; cd <= 1; cd++) {
                            sum += image[i + rd][j + cd];
                        }
                    }
                    // FIX 2: Apply clamping here
                    tempOutput[i][j] = clamp(sum / 9);
                }
            }
        }
        image = tempOutput;
    }

    ofstream outputFile(outputFileName);
    if (!outputFile.is_open()) {
        cout << "ERROR: could not create output file." << endl;
        return 1;
    }

    outputFile << rows << " " << cols << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            outputFile << image[i][j] << (j == cols - 1 ? "" : " ");
        }
        outputFile << endl;
    }
    outputFile.close();

    cout << "Denoising complete using " << filterType << " for " << iterations << " iterations." << endl;
    return 0;
}