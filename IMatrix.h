#pragma once

#include <cstddef>
#include <string>

template <typename T>
class IMatrix {
public:
    virtual ~IMatrix() = default;

    virtual std::size_t getRows() const = 0;
    virtual std::size_t getCols() const = 0;
    virtual void print() const = 0;
    virtual std::string getType() const = 0;
};
