#pragma once

#include "IMatrix.h"
#include "MatrixException.h"

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Matrix : public IMatrix<T> {
private:
    std::size_t rows;
    std::size_t cols;
    std::vector<std::vector<T>> data;

protected:
    virtual void validateAssignment(std::size_t, std::size_t) const {}

    void checkBounds(std::size_t r, std::size_t c) const {
        if (r >= rows || c >= cols) {
            throw MatrixException("Ինդեքսը դուրս է մատրիցայի սահմաններից:");
        }
    }

public:
    Matrix() : rows(0), cols(0) {}

    Matrix(std::size_t r, std::size_t c, T initialValue = T()) : rows(r), cols(c) {
        if (r == 0 || c == 0) {
            throw MatrixException("Մատրիցայի չափերը չեն կարող լինել 0:");
        }
        data.assign(rows, std::vector<T>(cols, initialValue));
    }

    Matrix(const Matrix<T>& other)
        : rows(other.rows), cols(other.cols), data(other.data) {}

    Matrix<T>& operator=(const Matrix<T>& other) {
        if (this != &other) {
            validateAssignment(other.rows, other.cols);
            auto newData = other.data;
            data.swap(newData);
            rows = other.rows;
            cols = other.cols;
        }
        return *this;
    }

    virtual ~Matrix() override {}

    std::size_t getRows() const override { return rows; }
    std::size_t getCols() const override { return cols; }

    void setElement(std::size_t r, std::size_t c, const T& value) {
        checkBounds(r, c);
        data[r][c] = value;
    }

    T getElement(std::size_t r, std::size_t c) const {
        checkBounds(r, c);
        return data[r][c];
    }

    std::string getType() const override {
        return "Ընդհանուր մատրիցա (" + std::to_string(rows) + "x" + std::to_string(cols) + ")";
    }

    void print() const override {
        std::cout << getType() << ":\n";
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < cols; ++j) {
                std::cout << std::setw(6) << data[i][j] << " ";
            }
            std::cout << "\n";
        }
    }

    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows != other.rows || cols != other.cols) {
            throw MatrixException("Գումարման համար մատրիցների չափերը պետք է համընկնեն:");
        }
        Matrix<T> result(rows, cols);
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < cols; ++j) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    Matrix<T> operator-(const Matrix<T>& other) const {
        if (rows != other.rows || cols != other.cols) {
            throw MatrixException("Հանման համար մատրիցների չափերը պետք է համընկնեն:");
        }
        Matrix<T> result(rows, cols);
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < cols; ++j) {
                result.data[i][j] = data[i][j] - other.data[i][j];
            }
        }
        return result;
    }

    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols != other.rows) {
            throw MatrixException("Բազմապատկման համար առաջին մատրիցի սյուների քանակը պետք է հավասար լինի երկրորդի տողերի քանակին:");
        }
        Matrix<T> result(rows, other.cols, T());
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < other.cols; ++j) {
                for (std::size_t k = 0; k < cols; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    Matrix<T> operator*(const T& scalar) const {
        Matrix<T> result(rows, cols);
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < cols; ++j) {
                result.data[i][j] = data[i][j] * scalar;
            }
        }
        return result;
    }
};
