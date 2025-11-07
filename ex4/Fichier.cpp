#include <iostream>
#include <vector>
#include <memory>
#include <string>

class NoeudFichier {
public:
    virtual std::string nom() const = 0;
    virtual int taille() const = 0;
    virtual ~NoeudFichier() = default;
};

class Fichier : public NoeudFichier {
    std::string _nom;
    int _taille;
public:
    Fichier(const std::string& nom, int taille) : _nom(nom), _taille(taille) {}
    std::string nom() const override { return _nom; }
    int taille() const override { return _taille; }
};

class Dossier : public NoeudFichier {
    std::string _nom;
    std::vector<std::unique_ptr<NoeudFichier>> enfants;
public:
    Dossier(const std::string& nom) : _nom(nom) {}
    void ajouter(std::unique_ptr<NoeudFichier> nf) {
        enfants.push_back(std::move(nf));
    }
    std::string nom() const override { return _nom; }
    int taille() const override {
        int total = 0;
        for (const auto& e : enfants)
            total += e->taille();
        return total;
    }
};

int main() {
    auto root = std::make_unique<Dossier>("root");

    root->ajouter(std::make_unique<Fichier>("file1.txt", 100));
    root->ajouter(std::make_unique<Fichier>("file2.txt", 200));

    auto sousDossier = std::make_unique<Dossier>("docs");
    sousDossier->ajouter(std::make_unique<Fichier>("doc1.pdf", 300));
    sousDossier->ajouter(std::make_unique<Fichier>("doc2.pdf", 400));

    root->ajouter(std::move(sousDossier));

    std::cout << "Taille totale du dossier " << root->nom() << " : " << root->taille() << " octets\n";

    return 0;
}
