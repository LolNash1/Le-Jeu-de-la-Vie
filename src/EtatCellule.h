#pragma once

class EtatCellule {
public:
    EtatCellule();
    virtual ~EtatCellule();

    virtual bool estVivante() const = 0;
};
