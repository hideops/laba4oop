#include "figure.h"
#include <memory>
#include <iomanip>

using Fig = std::shared_ptr<Figure<double>>;

int main() {
    Array<Fig> figs;
    figs.push_back(std::make_shared<Trapezoid<double>>(
        Point<double>(0,0), Point<double>(8,0), Point<double>(6,4), Point<double>(2,4)
    ));
    figs.push_back(std::make_shared<Rhombus<double>>(Point<double>(0,0), 3));
    figs.push_back(std::make_shared<Pentagon<double>>(Point<double>(5,5), 2));

    std::cout << "=== мои фигуры ===\n";
    for (int i = 0; i < figs.size(); i++) {
        std::cout << "№" << i << "\n"
                  << "центр: " << figs[i]->center() << "\n"
                  << "фигура: " << *figs[i]
                  << "площадь: " << std::fixed << std::setprecision(2)
                  << double(*figs[i]) << "\n\n";
    }
    std::cout << "удаляю №1\n";
    figs.remove(1);
    std::cout << "осталось:\n";
    for (int i = 0; i < figs.size(); i++) {
        std::cout << *figs[i];
    }

    return 0;
}