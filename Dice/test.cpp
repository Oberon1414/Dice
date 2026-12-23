#include "pch.h"
#include <cassert>
#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <random>
#include <string>
#include <vector>

constexpr int kTrials = 1'000'000;

struct DiceGroup { int count; int sides; int modifier = 0; };


int dice(std::initializer_list<DiceGroup> groups) {
    static std::mt19937 generator(std::random_device{}());
    int total = 0;

    for (const DiceGroup& group : groups) {
        assert(group.count > 0 && group.sides > 0);
        std::uniform_int_distribution<int> roll(1, group.sides);
        for (int i = 0; i < group.count; ++i) {
            total += roll(generator);
        }
        total += group.modifier;
    }
    return total;
}

void PrintDistribution(int count, int sides) {
    const int max_sum = count * sides;
    std::vector<int> frequency(max_sum + 1, 0);

    for (int i = 0; i < kTrials; ++i) {
        int sum = dice({ { count, sides } });
        ++frequency[sum];
    }

    std::cout << '\n' << count << 'd' << sides << '\n';
    std::cout << "Sum    Rolls   Probability\n";
    for (int sum = count; sum <= max_sum; ++sum) {
        double percent = 100.0 * frequency[sum] / kTrials;
        // Одинаковый масштаб для всех графиков. Один знак # означает 0,5%.
        int length = static_cast<int>(percent * 2 + 0.5);
        std::cout << std::setw(3) << sum << std::setw(9) << frequency[sum]
            << std::setw(11) << percent << "%  "
            << std::string(length, '#') << '\n';
    }
}

int main() {
    std::cout << "2d6+2,3d10 = " << dice({ { 2, 6, 2 },{ 3, 10 } }) << '\n';
    std::cout << "Trials per distribution: " << kTrials << '\n';
    std::cout << std::fixed << std::setprecision(3);

    for (int sides : {6, 10}) {
        for (int count = 1; count <= 3; ++count) {
            PrintDistribution(count, sides);
        }
    }
    return 0;
}
