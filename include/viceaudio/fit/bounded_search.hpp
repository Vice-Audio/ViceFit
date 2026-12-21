// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace viceaudio::fit {

using Coordinates = std::array<double, 3>;

struct SearchPlan {
    Coordinates lower;
    Coordinates upper;
    Coordinates initial;
    std::array<double, 4> secondAxisSeeds;
    std::array<double, 2> thirdAxisSeeds;
    std::array<double, 2> lastTwoAxisSteps;
    double lossCeiling = std::numeric_limits<double>::infinity();
};

struct Estimate {
    double loss;
    Coordinates point;
};

template<class Loss>
Estimate minimize(const SearchPlan& plan, const Loss& loss) {
    for (std::size_t axis = 0; axis < plan.lower.size(); ++axis) {
        if (!std::isfinite(plan.upper[axis] - plan.lower[axis]) ||
            !(plan.lower[axis] <= plan.initial[axis] && plan.initial[axis] <= plan.upper[axis]))
            throw std::invalid_argument("invalid search bounds or initial point");
    }
    for (double seed : plan.secondAxisSeeds) {
        if (!(plan.lower[1] <= seed && seed <= plan.upper[1]))
            throw std::invalid_argument("invalid second-axis seed");
    }
    for (double seed : plan.thirdAxisSeeds) {
        if (!(plan.lower[2] <= seed && seed <= plan.upper[2]))
            throw std::invalid_argument("invalid third-axis seed");
    }
    for (double width : plan.lastTwoAxisSteps) {
        if (!std::isfinite(width) || !(width > 0.))
            throw std::invalid_argument("invalid search step");
    }
    if (std::isnan(plan.lossCeiling))
        throw std::invalid_argument("invalid loss ceiling");

    Estimate best{plan.lossCeiling, plan.initial};
    const auto offer = [&](const Coordinates& point) {
        const double value = loss(point);
        if (value < best.loss)
            best = {value, point};
    };

    offer(plan.initial);
    for (int bin = 0; bin <= 24; ++bin) {
        const double first = std::lerp(plan.lower[0], plan.upper[0], bin / 24.);
        for (double second : plan.secondAxisSeeds)
            for (double third : plan.thirdAxisSeeds)
                offer({first, second, third});
    }

    // Only a pass with no improvement halves the search mesh.
    Coordinates step{(plan.upper[0] - plan.lower[0]) / 24.,
                     plan.lastTwoAxisSteps[0], plan.lastTwoAxisSteps[1]};
    for (int pass = 0; pass < 96; ++pass) {
        const double before = best.loss;
        for (std::size_t axis = 0; axis < step.size(); ++axis) {
            const auto anchor = best.point;
            for (double direction : {-1., 1.}) {
                auto point = anchor;
                point[axis] = std::clamp(anchor[axis] + direction * step[axis],
                                         plan.lower[axis], plan.upper[axis]);
                if (point[axis] != anchor[axis])
                    offer(point);
            }
        }
        if (before == best.loss) {
            for (double& width : step)
                width *= .5;
            if (step[1] < .00001)
                break;
        }
    }
    return best;
}

} // namespace viceaudio::fit
