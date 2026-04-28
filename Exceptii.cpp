#include "Exceptii.h"

// CLASA DE BAZA

// initializeaza mesajul exceptiei
AdmitereException::AdmitereException(const std::string& m) : mesaj(m) {}

// returneaza mesajul exceptiei in formatul cerut de std::exception
const char* AdmitereException::what() const noexcept {
    return mesaj.c_str();
}

// IMPLEMENTARE EXCEPTII SPECIFICE

// fiecare exceptie apeleaza constructorul clasei de baza

NotaInvalidaException::NotaInvalidaException(const std::string& m) : AdmitereException(m) {}

VarstaInvalidaException::VarstaInvalidaException(const std::string& m) : AdmitereException(m) {}

ExamenLipsaException::ExamenLipsaException(const std::string& m) : AdmitereException(m) {}

LocuriInvalideException::LocuriInvalideException(const std::string& m) : AdmitereException(m) {}