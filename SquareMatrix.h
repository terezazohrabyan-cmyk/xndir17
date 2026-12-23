#pragma once

#include "Matrix.h"
#include "MatrixException.h"

#include <cstddef>
#include <string>

template <typename T>
class SquareMatrix : public Matrix<T> {
protected:
    void validateAssignment(std::size_t r, std::size_t c) const override {
        if (r == 0 || r != c) {
            throw MatrixException("Քառակուսի մատրիցայի չափերը պետք է լինեն հավասար և դրական։");
        }
    }

public:
    SquareMatrix(std::size_t size, T initialValue = T())
        : Matrix<T>(size, size, initialValue) {}

    std::string getType() const override {
        return "Քառակուսի մատրիցա (" + std::to_string(this->getRows()) + "x" + std::to_string(this->getCols()) + ")";
    }

    T trace() const {
        T sum = T();
        for (std::size_t i = 0; i < this->getRows(); ++i) {
            sum += this->getElement(i, i);
        }
        return sum;
    }
};
