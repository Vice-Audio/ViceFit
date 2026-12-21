# ViceFit source notice

On 2026-11-28, Vice Audio extracted the three-coordinate search from Lamp's EQ Match. Commit `ae28b61919969d4f989b54088d2add6f1de5236f` introduced the search in `source/lamp/dsp/spectrum_fit_plan.hpp`. The coordinate and result types come from earlier Lamp code. Vice Audio adapted the search for standalone use by adding a caller-supplied plan and validating its bounds and seeds before the first loss evaluation. The original copyright notices are preserved. This revision is licensed under [MITNC-1.0](LICENSE.md). The earlier `v0.1.0-rc.1` release remains under AGPL-3.0-only.

## 한국어

2026-11-28에 Vice Audio는 Lamp의 EQ Match에서 3좌표 제한 탐색을 추출했습니다. 탐색 본문은 위 커밋에서 추가됐고, 좌표와 결과 형식은 이전 Lamp 코드에서 유래했습니다. 독립 라이브러리에서는 호출자가 탐색 계획을 전달하고 첫 손실 평가 전에 범위와 시작값을 검증하도록 변경했습니다. 헤더의 원저작권 고지를 유지합니다. 이 리비전에는 [MITNC-1.0](LICENSE.md)을 적용합니다. 기존 `v0.1.0-rc.1` 배포본은 AGPL-3.0-only를 유지합니다.
