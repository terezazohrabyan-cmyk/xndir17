#pragma once

#include <stdexcept>
#include <string>

class MatrixException : public std::runtime_error {
public:
    explicit MatrixException(const std::string& message)
        : std::runtime_error("Մատրիցայի սխալ: " + message) {}
};
