#pragma once
// マップ問い合わせ (Mbed非依存, ヘッダのみ)
#include <algorithm>
#include <cmath>
#include "FieldMap.h"

namespace FieldMap {

inline bool contains(const Rect& r, float x, float y)
{
    return x >= r.x0 && x < r.x1 && y >= r.y0 && y < r.y1;
}

// margin[m] だけ外側まで「中」とみなす
inline bool insideField(float x, float y, float margin = 0.0f)
{
    return x >= FIELD.x0 - margin && x <= FIELD.x1 + margin &&
           y >= FIELD.y0 - margin && y <= FIELD.y1 + margin;
}

// 矩形までの距離。内側なら0
inline float distanceToRect(const Rect& r, float x, float y)
{
    const float dx = std::max(std::max(r.x0 - x, 0.0f), x - r.x1);
    const float dy = std::max(std::max(r.y0 - y, 0.0f), y - r.y1);
    return std::sqrt(dx * dx + dy * dy);
}

// 最も近い壁までの距離。フィールド外なら負
inline float distanceToWall(float x, float y)
{
    return std::min(std::min(x - FIELD.x0, FIELD.x1 - x),
                    std::min(y - FIELD.y0, FIELD.y1 - y));
}

inline float distanceToObstacle(float x, float y)
{
    float best = 1e9f;
    for (int i = 0; i < NUM_OBSTACLES; ++i)
        best = std::min(best, distanceToRect(OBSTACLES[i].rect, x, y));
    return best;
}

inline Zone classify(float x, float y)
{
    if (!insideField(x, y)) return Zone::Outside;
    x = std::min(x, FIELD.x1 - 1e-4f);  // 右端・上端ちょうどでも判定できるように
    y = std::min(y, FIELD.y1 - 1e-4f);
    for (int i = 0; i < NUM_DIVIDERS; ++i)
        if (contains(DIVIDERS[i], x, y)) return Zone::Divider;
    if (contains(RED_START, x, y))  return Zone::RedStart;
    if (contains(BLUE_START, x, y)) return Zone::BlueStart;
    if (contains(BLUE_AREA, x, y))  return Zone::BlueArea;
    if (contains(RED_AREA, x, y))   return Zone::RedArea;
    if (contains(COMMON_MAIN, x, y) || contains(COMMON_NECK_L, x, y) ||
        contains(COMMON_NECK_R, x, y)) return Zone::Common;
    return Zone::Outside;
}

inline const Pose2D& startPose(Team t) { return t == Team::Red ? START_RED : START_BLUE; }

inline const char* zoneName(Zone z)
{
    switch (z) {
        case Zone::Common:    return "COMMON";
        case Zone::BlueArea:  return "BLUE_AREA";
        case Zone::RedArea:   return "RED_AREA";
        case Zone::RedStart:  return "RED_START";
        case Zone::BlueStart: return "BLUE_START";
        case Zone::Divider:   return "DIVIDER";
        default:              return "OUTSIDE";
    }
}

}  // namespace FieldMap
