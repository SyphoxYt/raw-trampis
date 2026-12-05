// Modified derivative of Wave Trail Draw Fix by NyteLyte; GPL-3.0 applies to this derived code.
// RawTrampis modifications are maintained by Trampis, 2026.
// Original project: https://github.com/nytelytee/geode-wave-trail-draw-fix
// Kept inside RawTrampis so Legacy Wave Trail has no separate-mod dependency.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <optional>
#include <tuple>
#include <vector>

#include <modules/config/config.hpp>
#include <Geode/Geode.hpp>
#include <Geode/binding/PointNode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;

namespace eclipse::hacks::Player::legacyTrail {
    constexpr float epsilon = 1e-5f;

    struct Subpart {
        std::optional<ccColor3B> color;
        float weight = 1.f;
        float opacity = 1.f;
        bool solidOnly = false;
        bool nonSolidOnly = false;
    };

    struct Part {
        float start = -1.f;
        float end = 1.f;
        float startOffset = 0.f;
        float endOffset = 0.f;
        std::optional<float> pulseOverride;
        std::optional<float> sizeOverride;
        std::vector<Subpart> subparts;
    };

    static std::vector<Part> const& defaultConfiguration() {
        // Matches the reference mod's default classic trail plus its translucent
        // nonsolid center band.
        static const std::vector<Part> parts = {
            Part{.subparts = {Subpart{.color = std::nullopt}}},
            Part{.start = -0.3333333f, .end = 0.3333333f,
                 .subparts = {Subpart{.color = ccColor3B{255, 255, 255}, .opacity = 0.65f,
                                      .nonSolidOnly = true}}}
        };
        return parts;
    }

    static std::optional<CCPoint> segmentIntersection(CCPoint a, CCPoint b, CCPoint c, CCPoint d) {
        if (a == b || c == d) return std::nullopt;
        CCPoint ab = b - a;
        CCPoint cd = d - c;
        float cross = ab.cross(cd);
        if (std::fabs(cross) < epsilon) return std::nullopt;
        CCPoint ac = c - a;
        float t = ac.cross(cd) / cross;
        float u = ac.cross(ab) / cross;
        if (t < -epsilon || t > 1.f + epsilon || u < -epsilon || u > 1.f + epsilon)
            return std::nullopt;
        return a + ab * t;
    }

    static CCPoint offsetPoint(std::optional<CCPoint> previous, CCPoint current,
                               std::optional<CCPoint> next, float distance) {
        if (!previous && next) {
            auto direction = current - *next;
            if (direction.isZero()) return current;
            return current + direction.getPerp().normalize() * distance;
        }
        if (previous && !next) {
            auto direction = current - *previous;
            if (direction.isZero()) return current;
            return current + direction.getRPerp().normalize() * distance;
        }
        if (!previous || !next) return current;

        auto incoming = current - *previous;
        auto outgoing = current - *next;
        if (incoming.isZero() || outgoing.isZero()) return current;
        CCPoint n1 = incoming.getRPerp().normalize();
        CCPoint n2 = outgoing.getPerp().normalize();
        CCPoint bisector = n1 + n2;
        if (bisector.isZero()) return current + n1 * distance;
        bisector.normalize();
        float denominator = std::sqrt(std::max(0.0001f, 0.5f + 0.5f * n1.dot(n2)));
        return current + bisector * (distance / denominator);
    }

    static std::pair<std::vector<CCPoint>, std::vector<bool>> createOffset(
        std::vector<CCPoint> const& path, float offset, float extensionLength) {
        std::vector<CCPoint> points;
        std::vector<bool> labels;
        if (path.size() < 2) return {points, labels};
        points.reserve(path.size());
        labels.reserve(path.size() - 1);

        for (size_t i = 0; i < path.size(); ++i) {
            auto current = path[i];
            std::optional<CCPoint> previous, next;
            if (i > 0) previous = path[i - 1];
            if (i + 1 < path.size()) next = path[i + 1];
            if (!previous && next) {
                auto direction = *next - current;
                if (!direction.isZero()) current -= direction.normalize() * extensionLength;
            } else if (previous && !next) {
                float length = previous->getDistance(current);
                auto direction = current - *previous;
                if (!direction.isZero())
                    current += direction.normalize() * ((length > extensionLength + 5.f) ? -5.f : extensionLength - length);
            }

            auto point = offsetPoint(previous, current, next, offset);
            points.push_back(point);
            if (!previous) continue;
            auto actualDirection = current - *previous;
            auto trailDirection = point - points[points.size() - 2];
            if (actualDirection.isZero() || trailDirection.isZero()) {
                labels.push_back(true);
                continue;
            }
            labels.push_back(actualDirection.normalize().dot(trailDirection.normalize()) >= -1.f + epsilon);
        }
        return {std::move(points), std::move(labels)};
    }

    // Repair reversed offset segments at their nearest crossing. All indices are
    // checked because very short and duplicate-heavy trails occur on reset.
    static void fixPoints(std::vector<CCPoint> const& path, float offset,
                          std::vector<CCPoint>& points, std::vector<bool>& labels,
                          std::vector<CCPoint> const& otherPoints) {
        if (points.size() < 3 || otherPoints.size() != points.size() || labels.size() + 1 != points.size()) return;
        for (size_t i = 0; i < labels.size(); ++i) {
            if (labels[i]) continue;
            if (i + 1 < labels.size() && !labels[i + 1] && i + 2 < path.size() &&
                path[i + 1].getDistanceSq(path[i]) > path[i + 2].getDistanceSq(path[i + 1])) continue;

            CCPoint nextP1, nextP2, prevP1, prevP2;
            bool nextFinished = false, prevFinished = false;
            if (i == 0) {
                nextP1 = points[0]; nextP2 = otherPoints[0];
            } else {
                nextP1 = points[i - 1];
                nextP2 = offsetPoint(path[i - 1], path[i], std::nullopt, offset);
            }
            if (i + 2 >= points.size()) {
                prevP1 = points.back(); prevP2 = otherPoints.back();
            } else {
                prevP1 = points[i + 2];
                prevP2 = offsetPoint(std::nullopt, path[i + 1], path[i + 2], offset);
            }

            for (size_t j = 2; j < points.size() + 1; ++j) {
                if (i + j >= points.size() && !nextFinished) {
                    nextFinished = true;
                    if (auto hit = segmentIntersection(points.back(), otherPoints.back(), nextP1, nextP2)) {
                        for (size_t k = i; k < points.size(); ++k) points[k] = *hit;
                        for (size_t k = i; k < labels.size(); ++k) labels[k] = true;
                        break;
                    }
                }
                if (i + 1 < j && !prevFinished) {
                    prevFinished = true;
                    if (auto hit = segmentIntersection(points[0], otherPoints[0], prevP1, prevP2)) {
                        for (size_t k = 0; k < i + 2; ++k) points[k] = *hit;
                        for (size_t k = 0; k < i + 1 && k < labels.size(); ++k) labels[k] = true;
                        break;
                    }
                }
                if (!nextFinished && i + j < points.size()) {
                    if (auto hit = segmentIntersection(points[i + j - 1], points[i + j], nextP1, nextP2)) {
                        for (size_t k = i; k < i + j; ++k) points[k] = *hit;
                        for (size_t k = i; k + 1 < i + j && k < labels.size(); ++k) labels[k] = true;
                        break;
                    }
                }
                if (!prevFinished && j <= i + 1) {
                    auto start = i + 1 - j;
                    if (auto hit = segmentIntersection(points[start], points[start + 1], prevP1, prevP2)) {
                        for (size_t k = start; k < i + 2; ++k) points[k] = *hit;
                        for (size_t k = start; k < i + 1 && k < labels.size(); ++k) labels[k] = true;
                        break;
                    }
                }
                if (nextFinished && prevFinished) break;
            }
        }
    }

    static void drawTriangle(CCDrawNode* node, CCPoint a, CCPoint b, CCPoint c, ccColor4B color) {
        if (!node) return;
        if (node->m_nBufferCount + 3u >= node->m_uBufferCapacity) {
            unsigned int oldCapacity = node->m_uBufferCapacity;
            unsigned int newCapacity = oldCapacity + std::max(oldCapacity, 3u);
            auto* buffer = static_cast<ccV2F_C4B_T2F*>(std::realloc(node->m_pBuffer, newCapacity * sizeof(ccV2F_C4B_T2F)));
            if (!buffer) return;
            node->m_pBuffer = buffer;
            node->m_uBufferCapacity = newCapacity;
        }
        node->m_pBuffer[node->m_nBufferCount++] = {{a.x, a.y}, color, {0.f, 0.f}};
        node->m_pBuffer[node->m_nBufferCount++] = {{b.x, b.y}, color, {0.f, 0.f}};
        node->m_pBuffer[node->m_nBufferCount++] = {{c.x, c.y}, color, {0.f, 0.f}};
        node->m_bDirty = true;
    }
}

namespace eclipse::hacks::Player {
    class $modify(LegacyWaveTrailDrawHook, HardStreak) {
        static void onModify(auto& self) {
            // Run after other HardStreak styling hooks so their color, pulse and
            // scale adjustments are respected by this draw path.
            (void) self.setHookPriority("HardStreak::updateStroke", 99999998);
        }

        void updateStroke(float dt) {
            if (!config::get<bool>("player.legacywavetrail", false)) {
                HardStreak::updateStroke(dt);
                return;
            }

            clear();
            if (!m_drawStreak || !m_pointArray || m_pointArray->count() <= 0 || getOpacity() == 0) return;
            auto position = getPosition();
            std::vector<CCPoint> path;
            path.reserve(static_cast<size_t>(m_pointArray->count()) + 1);
            for (unsigned int i = 0; i < static_cast<unsigned int>(m_pointArray->count()); ++i) {
                auto* point = static_cast<PointNode*>(m_pointArray->objectAtIndex(i));
                if (!point) continue;
                auto localPoint = point->m_point - position;
                if (path.empty() || path.back() != localPoint) path.push_back(localPoint);
            }
            auto current = m_currentPoint - position;
            if (path.empty() || path.back() != current) path.push_back(current);
            if (path.size() < 2) return;

            for (auto const& part : legacyTrail::defaultConfiguration()) {
                if (part.subparts.empty()) continue;
                float waveSize = part.sizeOverride.value_or(m_waveSize);
                float pulseSize = part.pulseOverride.value_or(m_pulseSize);
                float relativeFactor = 3.f * waveSize * pulseSize;
                float totalWidth = (part.endOffset + part.end * relativeFactor) -
                                   (part.startOffset + part.start * relativeFactor);
                float totalWeight = 0.f;
                for (auto const& subpart : part.subparts) totalWeight += subpart.weight;
                if (!std::isfinite(totalWeight) || totalWeight <= 0.f) continue;
                float oneWidth = totalWidth / totalWeight;
                float firstOffset = m_isFlipped ? part.endOffset + part.end * relativeFactor
                                                : part.startOffset + part.start * relativeFactor;
                float lastOffset = m_isFlipped ? part.startOffset + part.start * relativeFactor
                                               : part.endOffset + part.end * relativeFactor;
                if (m_isFlipped) oneWidth *= -1.f;

                auto [firstPoints, firstLabels] = legacyTrail::createOffset(path, firstOffset, relativeFactor);
                auto [lastPoints, lastLabels] = legacyTrail::createOffset(path, lastOffset, relativeFactor);
                if (firstPoints.size() != path.size() || lastPoints.size() != path.size()) continue;
                legacyTrail::fixPoints(path, firstOffset, firstPoints, firstLabels, lastPoints);

                auto previousPoints = firstPoints;
                float accumulatedWeight = part.subparts.front().weight;
                for (size_t band = 0; band < part.subparts.size(); ++band) {
                    float nextOffset = (band + 1 == part.subparts.size())
                        ? lastOffset : firstOffset + accumulatedWeight * oneWidth;
                    auto [nextPoints, nextLabels] = legacyTrail::createOffset(path, nextOffset, relativeFactor);
                    if (nextPoints.size() != path.size()) break;
                    legacyTrail::fixPoints(path, nextOffset, nextPoints, nextLabels, firstPoints);

                    auto const& subpart = part.subparts[band];
                    bool draw = (!subpart.solidOnly && !subpart.nonSolidOnly) ||
                                (subpart.solidOnly && m_isSolid) ||
                                (subpart.nonSolidOnly && !m_isSolid);
                    if (draw) {
                        auto rgb = subpart.color.value_or(getColor());
                        float opacity = std::clamp(subpart.opacity * static_cast<float>(getOpacity()), 0.f, 255.f);
                        auto color = geode::cocos::to4B(rgb, static_cast<GLubyte>(opacity));
                        for (size_t i = 0; i + 1 < previousPoints.size(); ++i) {
                            if (previousPoints[i] != previousPoints[i + 1])
                                legacyTrail::drawTriangle(this, previousPoints[i], previousPoints[i + 1], nextPoints[i + 1], color);
                            if (nextPoints[i] != nextPoints[i + 1])
                                legacyTrail::drawTriangle(this, nextPoints[i + 1], nextPoints[i], previousPoints[i], color);
                        }
                    }
                    previousPoints = std::move(nextPoints);
                    if (band + 1 < part.subparts.size()) accumulatedWeight += part.subparts[band + 1].weight;
                }
            }
        }
    };
}
