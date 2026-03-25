#include "collision.h"

#include <cmath>

namespace kebab {

static float DistancePointToSegment(Vector2 p, Vector2 a, Vector2 b) {
    Vector2 ab = {b.x - a.x, b.y - a.y};
    Vector2 ap = {p.x - a.x, p.y - a.y};
    float abLenSq = ab.x * ab.x + ab.y * ab.y;
    if (abLenSq <= 0.0001f) {
        float dx = p.x - a.x;
        float dy = p.y - a.y;
        return std::sqrt(dx * dx + dy * dy);
    }
    float t = (ap.x * ab.x + ap.y * ab.y) / abLenSq;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    Vector2 closest = {a.x + ab.x * t, a.y + ab.y * t};
    float dx = p.x - closest.x;
    float dy = p.y - closest.y;
    return std::sqrt(dx * dx + dy * dy);
}

bool Collision::IntersectsSkewer(const ItemState& item, const Skewer& skewer) {
    Vector2 origin = skewer.Origin();
    Vector2 tip = {origin.x + skewer.Direction().x * skewer.Length(),
                   origin.y + skewer.Direction().y * skewer.Length()};
    float dist = DistancePointToSegment(item.position, origin, tip);
    return dist <= 18.0f;
}

} 
