#include "Admitere.h"
#include "Exceptii.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <string>

// creeaza tipul de examen in functie de facultate
std::shared_ptr<Examen> creeazaExamenPentruFacultate(std::ifstream& fin, const Facultate& facultate, float nota) {

    // pentru fiecare tip de examen se citesc datele suplimentare
    if (facultate.getTip_examen() == "DOSAR") {
        float mb;
        fin >> mb;
        return std::make_shared<ExamenDosar>(facultate.getMaterie_examen(), nota, mb);
    }

    if (facultate.getTip_examen() == "GRILA") {
        int nr;
        fin >> nr;
        return std::make_shared<ExamenGrila>(facultate.getMaterie_examen(), nota, nr);
    }

    if (facultate.getTip_examen() == "SCRIS") {
        int durata;
        fin >> durata;
        return std::make_shared<ExamenScris>(facultate.getMaterie_examen(), nota, durata);
    }

    // tipul nu este valid
    throw AdmitereException("Tip examen invalid.");
}


// sortare descrescatoare a admiterilor dupa nota finala
void SortAdmiteri(std::vector<Admitere>& admiteri, int nrCandidati) {

    for (int i = 0; i < nrCandidati - 1; i++) {
        for (int j = 0; j < nrCandidati - i - 1; j++) {

            if (admiteri[j].getNotaFinalaExamen() < admiteri[j + 1].getNotaFinalaExamen()) {
                // functie definita in admitere.h, admitere.cpp
                swap(admiteri[j], admiteri[j + 1]);
            }
        }
    }
}


// stabileste rezultatele admiterii
void stabilesteRezultate(std::vector<Admitere>& admiteri, const std::vector<Facultate>& facultati, int nrFacultati, int nrCandidati) {

    SortAdmiteri(admiteri, nrCandidati);

    // pentru fiecare facultate se parcurg admiterile pana cand se ocupa locurile
    for (int i = 0; i < nrFacultati; i++) {

        int locuriOcupate = 0;

        for (int j = 0; j < nrCandidati; j++) {

            if (admiteri[j].getFacultate().getNume() == facultati[i].getNume()
                && admiteri[j].getFacultate().getSpecializare() == facultati[i].getSpecializare()) {

                if (locuriOcupate < facultati[i].getNr_locuri()) {
                    admiteri[j].setRezultat("Admis");
                    locuriOcupate++;
                } else {
                    admiteri[j].setRezultat("Respins");
                }
            }
        }
    }
}


int main() {
    try {
        int nrFacultati = 0;     
        int nrCandidati = 0;    
        bool candidatiCititi = false;

        std::vector<Facultate> facultati;
        std::vector<Admitere> admiteri;

        // se citesc facultatile din fisier
        std::ifstream finFacultati("facultati.txt");

        if (!finFacultati.is_open()) {
            throw AdmitereException("Nu s-a putut deschide fisierul cu facultati.");
        }

        finFacultati >> nrFacultati;

        if (!finFacultati || nrFacultati <= 0) {
            throw AdmitereException("Numar invalid de facultati.");
        }

        for (int i = 0; i < nrFacultati; i++) {
            std::string nume, specializare, materie, tipExamen;
            int nrLocuri;

            finFacultati >> nume >> specializare >> materie >> nrLocuri >> tipExamen;

            // creare obiect Facultate si adaugare in vector
            Facultate f(nume, specializare, materie, nrLocuri, tipExamen);
            facultati.push_back(f);
        }

        int optiune;

        // meniu
        do {
            std::cout << "\n--------- MENIU ---------\n";
            std::cout << "1. Citeste candidatii din fisier\n";
            std::cout << "2. Afiseaza rezultatele pe ecran\n";
            std::cout << "3. Afiseaza rezultatele in fisier\n";
            std::cout << "0. Iesire\n";
            std::cout << "Alege optiunea: ";
            std::cin >> optiune;
            std::cout << "-------------------------\n" << "\n";

            switch (optiune) {

            // optiunea 1 citeste candidatii din fisier si creeaza obiecte de tip admitere
            case 1: {
                std::ifstream finCandidati("candidati.txt");

                if (!finCandidati.is_open()) {
                    throw AdmitereException("Nu s-a putut deschide fisierul cu candidati.");
                }

                int totalCandidati;

                finCandidati >> totalCandidati;

                if (!finCandidati || totalCandidati <= 0) {
                    throw AdmitereException("Numar invalid de candidati.");
                }

                // resetare vector si contor (evita duplicarea datelor)
                admiteri.clear();
                nrCandidati = 0;

                for (int i = 0; i < totalCandidati; i++) {
                    try {
                        std::string nume, prenume;
                        int varsta;
                        float medieBac;
                        int nrFacultate;
                        float nota;

                        finCandidati >> nume >> prenume >> varsta >> medieBac >> nrFacultate >> nota;

                        // validare index facultate
                        if (nrFacultate < 1 || nrFacultate > nrFacultati) {
                            throw AdmitereException("Facultate invalida.");
                        }

                        Candidat c(nume, prenume, varsta, medieBac);
                        Facultate f = facultati[nrFacultate - 1];

                        // creare examen specific facultatii
                        std::shared_ptr<Examen> e = creeazaExamenPentruFacultate(finCandidati, f, nota);

                        // creare obiect Admitere
                        Admitere a(c, f, e);

                        admiteri.push_back(a);
                        nrCandidati++;
                    }
                    catch (...) {
                        // daca apare eroare, candidatul este ignorat
                        std::cout << "Candidat invalid\n";
                    }
                }

                // stabilire rezultate (admis / respins)
                stabilesteRezultate(admiteri, facultati, nrFacultati, nrCandidati);

                candidatiCititi = true;
                std::cout << "Candidatii au fost cititi din fisier.\n";
                break;
            }

            // optiunea 2 afiseaza candidatii + rezultatele corespunzatoare pe ecran
            case 2: {
                // verificare daca exista date
                if (!candidatiCititi) {
                    std::cout << "Mai intai trebuie sa citesti candidatii din fisier.\n";
                    break;
                }

                for (int i = 0; i < nrCandidati; i++) {
                    std::cout << admiteri[i] << "\n";
                }

                break;
            }

            // optiunea 3 afiseaza candidatii + rezultatele corespunzatoare in fisier
            case 3: {
                // verificare daca exista date
                if (!candidatiCititi) {
                    std::cout << "Mai intai trebuie sa citesti candidatii din fisier.\n";
                    break;
                }

                std::ofstream fout("rezultate.txt");

                if (!fout.is_open()) {
                    throw AdmitereException("Nu s-a putut deschide fisierul rezultate.txt.");
                }

                for (int i = 0; i < nrCandidati; i++) {
                    fout << admiteri[i] << "\n";
                }

                std::cout << "Rezultatele au fost scrise in rezultate.txt.\n";
                break;
            }

            // iesire din program
            case 0:
                std::cout << "Program inchis.\n";
                break;

            // caz invalid
            default:
                std::cout << "Optiune invalida.\n";
            }

        } while (optiune != 0);

    }
    catch (std::exception& e) {
        // tratare generala a exceptiilor
        std::cout << e.what();
    }

    return 0;
}