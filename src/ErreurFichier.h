#ifndef ERREURFICHIER_H
#define ERREURFICHIER_H

#include <stdexcept>
#include <string>

class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(std::string message);
};

#endif
