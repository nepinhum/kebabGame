#pragma once

namespace kebab::config {

constexpr int kScreenWidth = 540;
constexpr int kScreenHeight = 960;
constexpr int kTargetFps = 60;

constexpr float kGravity = 520.0f;
constexpr float kSpawnIntervalSec = 0.95f;
constexpr float kSpawnIntervalMinSec = 0.45f;
constexpr float kSpawnRampDurationSec = 90.0f;
constexpr float kItemAnimFps = 12.0f;

constexpr float kSkewerLength = 620.0f;
constexpr float kSkewerThickness = 10.0f;
constexpr float kSkewerAngleDeg = 90.0f;
constexpr float kSkewerCapacity = 6.0f;
constexpr float kSkewerItemSpacing = 55.0f;
constexpr float kSkewerThrustDistance = 300.0f;
constexpr float kSkewerThrustDuration = 0.16f;
constexpr float kSkewerThrustCooldown = 0.28f;

constexpr int kMaxActiveItems = 32;
constexpr int kStartingLives = 3;

}
