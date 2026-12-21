// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#include <viceaudio/fit/bounded_search.hpp>

#include <iostream>

using namespace viceaudio::fit;

int main() {
    const SearchPlan plan{
        {-5., -5., -5.}, {5., 5., 5.}, {0., 0., 0.},
        {-3., -1., 1., 3.}, {-2., 2.}, {1., 1.}
    };
    const Coordinates target{1.2, -2.3, 4.1};
    int calls = 0;
    bool inBounds = true;
    const auto optimum = minimize(plan, [&](const Coordinates& point) {
        ++calls;
        double total = 0.;
        for (std::size_t axis = 0; axis < point.size(); ++axis) {
            inBounds &= plan.lower[axis] <= point[axis] && point[axis] <= plan.upper[axis];
            const double error = point[axis] - target[axis];
            total += error * error;
        }
        return total;
    });
    if (!inBounds || calls < 201 || calls > 777 || !(optimum.loss < 1e-9)) {
        std::cerr << "bounded quadratic fit failed\n";
        return 1;
    }

    const auto tie = minimize(plan, [](const auto&) { return 2.; });
    if (tie.point != plan.initial || tie.loss != 2.) {
        std::cerr << "ties replaced the initial evaluation\n";
        return 1;
    }

    auto capped = plan;
    capped.lossCeiling = 3.;
    const auto noImprovement = minimize(capped, [](const auto&) {
        return std::numeric_limits<double>::quiet_NaN();
    });
    if (noImprovement.point != capped.initial || noImprovement.loss != capped.lossCeiling) {
        std::cerr << "NaN loss did not preserve the fallback\n";
        return 1;
    }

    auto invalid = plan;
    invalid.lower[2] = 6.;
    bool evaluated = false;
    try {
        (void)minimize(invalid, [&](const auto&) { evaluated = true; return 1.; });
    } catch (const std::invalid_argument&) {
        if (!evaluated) {
            std::cout << "Vice Fit standalone checks passed (" << calls
                      << " bounded quadratic evaluations)\n";
            return 0;
        }
    }
    std::cerr << "invalid bounds were not rejected before an evaluation\n";
    return 1;
}
