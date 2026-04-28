#pragma once

#include <exception>
#include <string>

// CLASA DE BAZA
// clasa generala pentru toate exceptiile din program
class AdmitereException : public std::exception {
protected:
    std::string mesaj; // mesajul asociat exceptiei

public:
    // constructor care primeste mesajul
    explicit AdmitereException(const std::string& m);

    // suprascrie metoda what() din std::exception si returneaza mesajul exceptiei
    const char* what() const noexcept override;
};


// EXCEPTII SPECIFICE

// exceptie pentru note invalide
class NotaInvalidaException : public AdmitereException {
public:
    explicit NotaInvalidaException(const std::string& m);
};

// exceptie pentru varsta invalida
class VarstaInvalidaException : public AdmitereException {
public:
    explicit VarstaInvalidaException(const std::string& m);
};

// exceptie pentru lipsa examenului
class ExamenLipsaException : public AdmitereException {
public:
    explicit ExamenLipsaException(const std::string& m);
};

// exceptie pentru numar invalid de locuri
class LocuriInvalideException : public AdmitereException {
public:
    explicit LocuriInvalideException(const std::string& m);
};