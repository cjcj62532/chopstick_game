#include <iostream>

#include "Hand.h"
#include "RuleSet.h"

void printResult(const char* mode, const RuleSet& rules) {
    std::cout << mode
        << " | 2+1 = " << rules.attackResult(2, 1)
        << ", 3+2 = " << rules.attackResult(3, 2)
        << ", 4+2 = " << rules.attackResult(4, 2)
        << '\n';
}

int main() {
    const EliminationRules elimination;
    const ModuloRules modulo;

    printResult("Default", elimination);
    printResult("Modulo", modulo);

    Hand hand;
    hand.setFingers(0);
    const bool accepted = hand.setFingers(5);

    std::cout << std::boolalpha
        << "Hand: fingers=" << hand.getFingers()
        << ", active=" << hand.isActive()
        << ", accepted 5=" << accepted << '\n';
}