#include "Admitere.h"
#include "Exceptii.h"

#include <utility>

// ADMITERE

Admitere::Admitere()
    : examen(nullptr), rezultat("Necalculat") {}

Admitere::Admitere(const Candidat& c, const Facultate& f, std::shared_ptr<Examen> e)
    : candidat(c), facultate(f), examen(e), rezultat("Necalculat") {}

Admitere::Admitere(const Admitere& a)
    : candidat(a.candidat), facultate(a.facultate), examen(a.examen ? a.examen->clone() : nullptr), rezultat(a.rezultat) {}

Admitere& Admitere::operator=(Admitere a) {
    swap(*this, a);
    return *this;
}

void swap(Admitere& a, Admitere& b) {
    using std::swap;

    swap(a.candidat, b.candidat);
    swap(a.facultate, b.facultate);
    swap(a.examen, b.examen);
    swap(a.rezultat, b.rezultat);
}


void Admitere::setRezultat(const std::string& r) {
    rezultat = r;
}

// returneaza nota finala calculata de examen
float Admitere::getNotaFinalaExamen() const {
    if (examen == nullptr) {
        throw ExamenLipsaException("Nu se poate obtine nota finala fara examen.");
    }

    return examen->calculeazaNotaFinala();
}

const Facultate& Admitere::getFacultate() const {
    return facultate;
}

const Candidat& Admitere::getCandidat() const {
    return candidat;
}

// verifica daca examenul este de tip dosar
bool Admitere::areExamenDosar() const {
    return std::dynamic_pointer_cast<ExamenDosar>(examen) != nullptr;
}


// afisare admitere
std::ostream& operator<<(std::ostream& out, const Admitere& a) {
    out << "-----------------------\n";
    out << a.candidat;
    out << a.facultate;

    if (a.examen != nullptr) {
        out << *a.examen;
    } else {
        out << "Examen lipsa\n";
    }

    out << "Rezultat: " << a.rezultat << "\n";

    if (a.areExamenDosar()) {
        out << "Observatie: examenul este de tip dosar.\n";
    }
    out << "-----------------------\n";

    return out;
}