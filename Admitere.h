#pragma once

#include "Candidat.h"
#include "Facultate.h"
#include "Examen.h"

#include <iostream>
#include <memory>
#include <string>

// leaga un candidat de o facultate si de examenul sustinut
class Admitere {
    Candidat candidat;
    Facultate facultate;
    std::shared_ptr<Examen> examen;

    std::string rezultat;

public:
    Admitere();
    Admitere(const Candidat& c, const Facultate& f, std::shared_ptr<Examen> e);

    Admitere(const Admitere& a);
    Admitere& operator=(Admitere a);

    // seteaza admis/respins
    void setRezultat(const std::string& r);

    float getNotaFinalaExamen() const;
    const Facultate& getFacultate() const;
    const Candidat& getCandidat() const;

    // verifica daca examenul este de tip dosar
    bool areExamenDosar() const;

    // interschimbarea a doua admiteri
    friend void swap(Admitere& a, Admitere& b);
    
    friend std::ostream& operator<<(std::ostream& out, const Admitere& a);
};