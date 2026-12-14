#pragma once
//  座標系:
//    原点 = 競技エリア内側(周囲の壁150mmの内側)の左下隅
//    +X = 右(赤陣側), +Y = 上(石置き場側)
//    単位 = m

#include <cstdint>

namespace FieldMap {

struct Rect {
    float x0;
    float y0;
    float x1;
    float y1;
};

struct Pose2D {
    float x_m;
    float y_m;
    float yaw_rad;
};

struct Obstacle {
    Rect rect;
    float height_m;
};

enum class Team : uint8_t { Red = 0, Blue = 1 };

enum class Zone : uint8_t {
    Outside = 0,
    Common,
    BlueArea,
    RedArea,
    RedStart,
    BlueStart,
    Divider
};

// フィールド全体 
constexpr float FIELD_WIDTH_M = 5.700f;
constexpr float FIELD_HEIGHT_M = 3.700f;
constexpr float WALL_THICKNESS_M = 0.150f;
constexpr Rect FIELD = {0.000f, 0.000f, 5.700f, 3.700f};

// 床
constexpr Rect BLUE_AREA = {0.000f, 0.900f, 1.100f, 3.700f};
constexpr Rect RED_AREA = {4.600f, 0.900f, 5.700f, 3.700f};
constexpr Rect RED_START = {0.000f, 0.000f, 0.850f, 0.850f};
constexpr Rect BLUE_START = {4.850f, 0.000f, 5.700f, 0.850f};
constexpr Rect COMMON_MAIN = {1.150f, 0.000f, 4.550f, 3.700f};
constexpr Rect COMMON_NECK_L = {0.900f, 0.000f, 1.150f, 0.850f};
constexpr Rect COMMON_NECK_R = {4.550f, 0.000f, 4.800f, 0.850f};

constexpr int NUM_DIVIDERS = 6;
constexpr Rect DIVIDERS[NUM_DIVIDERS] = {
    {1.100f, 0.900f, 1.150f, 3.700f},  // 青陣と共通エリア
    {0.000f, 0.850f, 1.150f, 0.900f},  // 青陣とスタートゾーン
    {0.850f, 0.000f, 0.900f, 0.850f},  // 左下側仕切り
    {4.550f, 0.900f, 4.600f, 3.700f},  // 赤陣と共通エリア
    {4.550f, 0.850f, 5.700f, 0.900f},  // 赤陣とスタートゾーン
    {4.800f, 0.000f, 4.850f, 0.850f}   // 右下側仕切り
};

constexpr int NUM_OBSTACLES = 3;
constexpr Obstacle OBSTACLES[NUM_OBSTACLES] = {
    {{0.000f, 1.900f, 0.500f, 3.700f}, 0.300f},  // 青土台 500 x 1800, H=300mm
    {{5.200f, 1.900f, 5.700f, 3.700f}, 0.300f},  // 赤土台 500 x 1800, H=300mm
    {{1.950f, 3.300f, 3.750f, 3.700f}, 0.500f}   // 石置き場 1800 x 400, H=500mm
};
constexpr Rect BLUE_PLATFORM = {0.000f, 1.900f, 0.500f, 3.700f};
constexpr Rect RED_PLATFORM = {5.200f, 1.900f, 5.700f, 3.700f};
constexpr Rect STONE_AREA = {1.950f, 3.300f, 3.750f, 3.700f};

// スタート姿勢 
// 各スタートゾーンの仮中心・+Y向き。実際の初期位置と照合して調整する。
constexpr Pose2D START_RED = {0.425f, 0.425f, 1.57079632679f};
constexpr Pose2D START_BLUE = {5.275f, 0.425f, 1.57079632679f};

}
