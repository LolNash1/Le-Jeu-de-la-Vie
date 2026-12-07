#ifndef ETATCELLULE_H
#define ETATCELLULE_H

class EtatCellule
{
public:
    EtatCellule();
    virtual ~EtatCellule();

    // Le = 0 oblige chaque classe fille à donner sa propre réponse.
    virtual bool estVivante() const = 0;
};

#endif
