# Vice Fit

[![MITNC-1.0 license](https://img.shields.io/badge/License-MITNC--1.0-2563eb)](LICENSE.md)

**English** | [한국어](README.ko.md)

Vice Fit is a header-only C++20 bounded minimizer for three real coordinates. It
accepts a caller-supplied loss function and has no runtime dependencies.

Use the `ViceFit::ViceFit` target with CMake's `add_subdirectory`, or add
`include/` to the compiler's include path and include
`<viceaudio/fit/bounded_search.hpp>`.

```cpp
#include <viceaudio/fit/bounded_search.hpp>

const viceaudio::fit::SearchPlan plan{
    {-5., -5., -5.}, {5., 5., 5.}, {0., 0., 0.},
    {-3., -1., 1., 3.}, {-2., 2.}, {1., 1.}
};
const auto estimate = viceaudio::fit::minimize(plan, [](const auto& point) {
    const double x = point[0] - 1.;
    const double y = point[1] + 2.;
    return x * x + y * y + point[2] * point[2];
});
```

The search evaluates the initial point, then 25 evenly spaced first-axis
positions paired with four second-axis and two third-axis seeds. It refines the
best point by stepping along each axis for up to 96 passes. A pass with no
improvement halves the steps, and refinement stops once the second-axis step
drops below `1e-5`. At most 777 loss calls are made, all inside the bounds.

The returned point and loss are updated only on strict improvement. Ties and
NaN loss values do not replace the current point. If no loss is below
`lossCeiling`, the result contains the initial point and the ceiling. Invalid
bounds, seeds or steps throw `std::invalid_argument`.

On 2026-11-28, Vice Audio extracted the three-coordinate search from Lamp's EQ Match.
Commit `ae28b619` introduced the search in `source/lamp/dsp/spectrum_fit_plan.hpp`.
The coordinate and result types come from earlier Lamp code. For standalone use,
Vice Audio added a search plan that accepts caller-supplied bounds and seeds
and validates them before the first loss evaluation. Existing NLopt
callers need an adapter, and the result can be a local minimum.

## Verify the standalone library

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

This revision is licensed under [MITNC-1.0](LICENSE.md). The earlier `v0.1.0-rc.1` release remains under AGPL-3.0-only.


[Source notice / 변경 고지](NOTICE.md)
