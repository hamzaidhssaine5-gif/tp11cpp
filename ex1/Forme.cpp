#include <iostream>
#include <vector>
#include <memory>

class Forme {
public:
    virtual double aire() const = 0;
    virtual ~Forme() = default;
};

class Cercle : public Forme {
    double rayon;
public:
    Cercle(double r) : rayon(r) {}
    double aire() const override {
        return 3.14159 * rayon * rayon;
    }
};

class Rectangle : public Forme {
    double longueur, largeur;
public:
    Rectangle(double l, double L) : longueur(l), largeur(L) {}
    double aire() const override {
        return longueur * largeur;
    }
};

int main() {
    int n;
    std::cin >> n;
    std::vector<std::unique_ptr<Forme>> formes;
    for (int i = 0; i < n; ++i) {
        int choix;
        std::cin >> choix;
        if (choix == 1) {
            double r;
            std::cin >> r;
            formes.push_back(std::make_unique<Cercle>(r));
        } else if (choix == 2) {
            double l, L;
            std::cin >> l >> L;
            formes.push_back(std::make_unique<Rectangle>(l, L));
        } else {
            --i;
        }
    }
    for (const auto& f : formes) {
        std::cout << f->aire() << "\n";
    }
    return 0;
}
