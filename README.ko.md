# Vice Fit

[![MITNC-1.0 라이선스](https://img.shields.io/badge/License-MITNC--1.0-2563eb)](LICENSE.md)

[English](README.md) | **한국어**

Vice Fit은 실수 좌표 3개의 범위 안에서 손실을 최소화하는 헤더 전용 C++20 라이브러리입니다.
사용자가 제공한 손실 함수를 평가하며, 런타임 의존성은 없습니다.

CMake에서 `add_subdirectory`로 가져온 뒤 `ViceFit::ViceFit` 타깃을 사용하세요.
컴파일러의 헤더 검색 경로에 `include/`를 추가하고
`<viceaudio/fit/bounded_search.hpp>`를 직접 포함해도 됩니다.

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

먼저 초기점을 평가합니다. 이어 첫째 축의 등간격 좌표 25개를 둘째 축의 시작값
4개, 셋째 축의 시작값 2개와 조합해 평가합니다. 가장 낮은 손실을 찾은 점에서
각 축을 따라 이동하며 최대 96회 탐색합니다. 한 회차 동안 손실이 줄지 않으면
이동 간격을 절반으로 줄이고, 둘째 축의 간격이 `1e-5` 미만이면 탐색을
끝냅니다. 손실 함수는 지정한 범위 안에서만 최대 777회 호출됩니다.

현재 손실보다 낮은 값이 나왔을 때만 결과의 좌표와 손실을 갱신합니다.
손실이 같거나 NaN이면 현재 결과를 유지합니다. `lossCeiling`보다 작은 손실을
찾지 못하면 초기점과 `lossCeiling`을 반환합니다. 범위, 시작값 또는 이동
간격이 유효하지 않으면 `std::invalid_argument` 예외가 발생합니다.

Vice Fit은 Vice Audio Lamp의 EQ Match에 적용한 제한 탐색을 사용합니다.
탐색 본문은 Lamp의 `source/lamp/dsp/spectrum_fit_plan.hpp`에 `ae28b619`에서
추가됐습니다. 좌표와 결과 표현은 그 이전 Lamp 코드에서 유래했으며, Vice Fit은
해당 출처를 유지하고 자체 탐색 계획으로 범위와 시작값을 받습니다. API는
3좌표 탐색을 지원합니다. 기존 NLopt 호출 코드를 연결하려면 어댑터가 필요하며,
탐색 결과는 국소 최솟값일 수 있습니다.

## 독립 라이브러리 검증

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

이 리비전에는 [MITNC-1.0](LICENSE.md)을 적용합니다. 기존 `v0.1.0-rc.1` 배포본은 AGPL-3.0-only를 유지합니다.
