#pragma once

#include <stdexcept>
#include <string>

class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(std::string message);
};