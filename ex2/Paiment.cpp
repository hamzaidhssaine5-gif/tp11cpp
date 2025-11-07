#include <iostream>
#include <vector>
#include <memory>

class Paiement {
public:
    virtual void effectuerPaiement(double montant) = 0;
    virtual ~Paiement() = default;
};

class PaiementCarte : public Paiement {
public:
    void effectuerPaiement(double montant) override {
        std::cout << "Paiement de " << montant << " DH par carte bancaire.\n";
    }
};

class PaiementEspece : public Paiement {
public:
    void effectuerPaiement(double montant) override {
        std::cout << "Paiement de " << montant << " DH en espèces.\n";
    }
};

int main() {
    std::vector<std::unique_ptr<Paiement>> paiements;
    paiements.push_back(std::make_unique<PaiementCarte>());
    paiements.push_back(std::make_unique<PaiementEspece>());
    paiements.push_back(std::make_unique<PaiementCarte>());

    double montants[] = {150.0, 75.5, 200.0};

    for (size_t i = 0; i < paiements.size(); ++i) {
        paiements[i]->effectuerPaiement(montants[i]);
    }

    return 0;
}
