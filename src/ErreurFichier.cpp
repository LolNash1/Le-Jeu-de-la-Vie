#include "ErreurFichier.h"

ErreurFichier::ErreurFichier(std::string message)
    : std::runtime_error(message) {
}