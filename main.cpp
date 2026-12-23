#include "IMatrix.h"
#include "Matrix.h"
#include "MatrixException.h"
#include "SquareMatrix.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

int main() {
    try {
        Matrix<int> A(2, 2);
        A.setElement(0, 0, 1); A.setElement(0, 1, 2);
        A.setElement(1, 0, 3); A.setElement(1, 1, 4);

        Matrix<int> B(2, 2);
        B.setElement(0, 0, 5); B.setElement(0, 1, 6);
        B.setElement(1, 0, 7); B.setElement(1, 1, 8);

        A.print();
        std::cout << "\n";
        B.print();
        std::cout << "\n";

        Matrix<int> sumMat = A + B;
        std::cout << "--- Գումարում (A + B) ---\n";
        sumMat.print();

        Matrix<int> diffMat = B - A;
        std::cout << "\n--- Հանում (B - A) ---\n";
        diffMat.print();

        Matrix<int> multMat = A * B;
        std::cout << "\n--- Բազմապատկում (A * B) ---\n";
        multMat.print();

        std::cout << "\n--- Պոլիմորֆիզմի ցուցադրում ---\n";
        std::vector<std::unique_ptr<IMatrix<double>>> shapes;

        auto m1 = std::make_unique<Matrix<double>>(2, 3, 1.5);
        auto sq1 = std::make_unique<SquareMatrix<double>>(3, 2.0);
        sq1->setElement(1, 1, 5.0);

        std::cout << "Քառակուսի մատրիցի անկյունագծի գումարը (Trace): " << sq1->trace() << "\n\n";

        shapes.push_back(std::move(m1));
        shapes.push_back(std::move(sq1));

        for (const auto& item : shapes) {
            item->print();
            std::cout << "\n";
        }

        std::cout << "--- Չափերի անհամապատասխանության ստուգում ---\n";
        Matrix<int> C(3, 2, 1);
        try {
            (void)(A + C);
            throw std::logic_error("Addition accepted incompatible dimensions");
        } catch (const MatrixException& ex) {
            std::cout << ex.what() << '\n';
        }

        try {
            (void)(A * C);
            throw std::logic_error("Multiplication accepted incompatible dimensions");
        } catch (const MatrixException& ex) {
            std::cout << ex.what() << '\n';
        }

        std::cout << "--- Քառակուսի մատրիցայի ձևի ստուգում ---\n";
        SquareMatrix<int> square(2, 7);
        Matrix<int>& base = square;
        try {
            base = C;
            throw std::logic_error("SquareMatrix accepted a rectangular matrix");
        } catch (const MatrixException& ex) {
            std::cout << ex.what() << '\n';
        }
        if (square.getRows() != 2 || square.getCols() != 2 || square.trace() != 14) {
            throw std::logic_error("Rejected assignment changed SquareMatrix");
        }
        base = B;
        if (square.getRows() != 2 || square.getCols() != 2 || square.trace() != 13) {
            throw std::logic_error("Valid square assignment failed");
        }
        std::cout << "Քառակուսի մատրիցայի ստուգումներն անցան։\n";

    } catch (const std::exception& ex) {
        std::cerr << "Այլ համակարգային սխալ -> " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
