#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <random>

using namespace std;

class VectorTransformer 
{
private:
    vector<vector<double>> matrix;
    vector<double> input, transformed;
    mutex mtx;

    void transposeMatrix() 
    {
        vector<vector<double>> transposed(matrix[0].size(), vector<double>(matrix.size()));
        for (size_t i = 0; i < matrix.size(); ++i) 
            for (size_t j = 0; j < matrix[0].size(); ++j) 
                transposed[j][i] = matrix[i][j];
        matrix = transposed;
    }

    void transformRow(size_t rowIndex) 
    {
        double result = 0.0;
        for (size_t j = 0; j < matrix[rowIndex].size(); ++j) 
            result += matrix[rowIndex][j] * input[j];

        lock_guard<mutex> lock(mtx);
        transformed[rowIndex] = result;
    }

    double computeConvolution() 
    {
        double conv = 0.0;
        for (size_t i = 0; i < transformed.size(); ++i) 
            conv += transformed[i] * transformed[transformed.size() - 1 - i];
        return conv;
    }

public:
    VectorTransformer(int rows, int cols) : 
        matrix(rows, vector<double>(cols)),
        input(cols),
        transformed(rows) 
    {
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> dis(-10.0, 10.0);

        for (auto& row : matrix)
            for (double& val : row)
                val = dis(gen);

        for (double& val : input)
            val = dis(gen);
    }

    void transform() 
    {
        transposeMatrix();
        vector<thread> threads;
        
        for (size_t i = 0; i < matrix.size(); ++i) 
            threads.emplace_back(&VectorTransformer::transformRow, this, i);

        for (auto& t : threads) 
            t.join();
    }

    void displayResults() 
    {
        cout << "Input Vector: ";
        for (double v : input) cout << v << " ";
        
        cout << "\nTransformed Vector: ";
        for (double v : transformed) cout << v << " ";
        
        cout << "\nConvolution: " << computeConvolution() << endl;
    }
};

int main() 
{
    int rows, cols;
    cout << "Enter matrix rows and columns:\n";
    cin >> rows >> cols;

    VectorTransformer transformer(rows, cols);
    transformer.transform();
    transformer.displayResults();

    return 0;
}
