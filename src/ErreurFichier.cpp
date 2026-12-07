#include "ErreurFichier.h"

// runtime_error garde le message. Le main le récupère avec what().
ErreurFichier::ErreurFichier(std::string message)
    : std::runtime_error(message)
{
}
