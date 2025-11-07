#include <iostream>
#include <vector>
#include <memory>

class Animal {
public:
    virtual void crier() const = 0;
    void info() const {
        std::cout << "Je suis un animal.\n";
    }
    virtual ~Animal() = default;
};

class Chien : public Animal {
public:
    void crier() const override {
        std::cout << "Wouf !\n";
    }
};

class Chat : public Animal {
public:
    void crier() const override {
        std::cout << "Miaou !\n";
    }
};

class Vache : public Animal {
public:
    void crier() const override {
        std::cout << "Meuh !\n";
    }
};

int main() {
    std::vector<std::unique_ptr<Animal>> animaux;
    animaux.push_back(std::make_unique<Chien>());
    animaux.push_back(std::make_unique<Chat>());
    animaux.push_back(std::make_unique<Vache>());

    for (const auto& a : animaux) {
        a->info();
        a->crier();
    }
    return 0;
}
