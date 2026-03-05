//
// Created by Mehrad Zamani on 2/25/2026.
//

#include "Pattern.h"
#include <cmath>
#include <stdexcept>

namespace Pattern {
    cl::PointD RotatePoint(const cl::PointD pt, const cl::PointD center, const double theta) {
        const double sinTheta{std::sin(theta)};
        const double cosTheta{std::cos(theta)};
        const double dx{pt.x - center.x};
        const double dy{pt.y - center.y};

        return cl::PointD{
            center.x + (dx * cosTheta - dy * sinTheta),
            center.y + (dx * sinTheta + dy * cosTheta)
        };
    }

    cl::PathsD RotatePattern(const cl::PathsD &pattern, const cl::PointD center, const double angle) {
        cl::PathsD newPattern{};
        cl::PathD newPath{};
        cl::PointD newPoint{};

        for (auto &path: pattern) {
            newPath.clear();

            for (auto &point: path) {
                newPoint = RotatePoint(point, center, angle);
                newPath.push_back(newPoint);
            }

            newPattern.push_back(newPath);
        }

        return newPattern;
    }

    /**
     * @brief Appends a single line segment to a pattern vector.
     * * @param pattern The target container for the new line.
     * @param start The starting coordinate.
     * @param end The ending coordinate.
     */
    void AddLine(cl::PathsD &pattern, const cl::PointD start, const cl::PointD end) {
        const cl::PathD line{start, end};
        pattern.push_back(line);
    }

    /**
     * @brief Calculates the exact geometric center of a bounding rectangle.
     * * @param bounds The target bounding box.
     * @return The center coordinate.
     */
    cl::PointD FrameCenter(const cl::RectD &bounds) {
        const double width = bounds.right - bounds.left;
        const double height = bounds.bottom - bounds.top;

        return cl::PointD{bounds.left + width / 2, bounds.top + height / 2};
    }

    /**
     * @brief Computes a circumscribed radius for generating patterns from the center out.
     * * Uses the Pythagorean theorem to ensure lines generated within this radius
     * will fully cover the rectangular bounds even when rotated.
     * * @param bounds The target bounding box.
     * @param safetyMargin Extra padding to guarantee complete coverage.
     * @return The calculated safe radius distance.
     */
    double SafeRadius(const cl::RectD &bounds, const double safetyMargin = 1.0) {
        const double width = bounds.right - bounds.left;
        const double height = bounds.bottom - bounds.top;

        return std::sqrt(width * width + height * height) / 2 + safetyMargin;
    }

    cl::PathsD LinePattern(const cl::RectD &bounds, const double angle, const double distance) {
        if (bounds.right <= bounds.left) {
            throw std::invalid_argument("bounds must have a positive width");
        }

        if (bounds.bottom <= bounds.top) {
            throw std::invalid_argument("bounds must have a positive height");
        }

        if (distance <= 0) {
            throw std::invalid_argument("distance must be positive");
        }

        cl::PathsD pattern{};
        cl::PointD start{};
        cl::PointD end{};

        const cl::PointD center{FrameCenter(bounds)};
        const double radius = SafeRadius(bounds);

        start = cl::PointD{center.x, center.y - radius};
        end = cl::PointD{center.x, center.y + radius};
        AddLine(pattern, start, end);

        double dx = distance;

        while (dx <= radius) {
            start.x = center.x - dx;
            end.x = center.x - dx;

            AddLine(pattern, start, end);

            start.x = center.x + dx;
            end.x = center.x + dx;
            AddLine(pattern, start, end);

            dx += distance;
        }

        pattern = RotatePattern(pattern, center, angle);

        return cl::RectClipLines(bounds, pattern);
    }

    cl::PathsD RectPattern(const cl::RectD &bounds, const double angle,
                           const double cellWidth, const double cellHeight) {
        if (bounds.right <= bounds.left) {
            throw std::invalid_argument("bounds must have a positive width");
        }

        if (bounds.bottom <= bounds.top) {
            throw std::invalid_argument("bounds must have a positive height");
        }

        if (cellWidth <= 0) {
            throw std::invalid_argument("cellWidth must be positive");
        }

        if (cellHeight <= 0) {
            throw std::invalid_argument("cellHeight must be positive");
        }

        const cl::PathsD rotatedVerticalLines{LinePattern(bounds, angle, cellWidth)};
        const cl::PathsD rotatedHorizontalLines{LinePattern(bounds, angle + std::numbers::pi / 2, cellHeight)};

        cl::ClipperD clipper{};

        clipper.AddOpenSubject(rotatedVerticalLines);
        clipper.AddOpenSubject(rotatedHorizontalLines);

        cl::PathsD closedParts{};
        cl::PathsD openParts{};

        clipper.Execute(cl::ClipType::Union, cl::FillRule::NonZero, closedParts, openParts);

        return openParts;
    }

    /**
     * @brief Generates parallel horizontal segments for constructing a hexagonal grid.
     * * @param pattern The target container to append the lines to.
     * @param edgeLength The side length of a single hexagon.
     * @param center The geometric center of the overall pattern.
     * @param radius The maximum safe boundary radius to generate lines out to.
     * @param dx The current x-axis offset.
     * @param dyInitial The starting y-axis offset for the loop.
     */
    void AddHorizontalLines(cl::PathsD &pattern, const double edgeLength, const cl::PointD center,
                            const double radius, const double dx, const double dyInitial) {
        cl::PointD start{};
        cl::PointD end{};

        const double triangleHeight{std::sqrt(3) * edgeLength / 2};

        double dy{dyInitial};

        start.x = center.x + dx;
        end.x = center.x + (dx + edgeLength);

        while (dy <= radius) {
            start.y = center.y + dy;
            end.y = center.y + dy;

            AddLine(pattern, start, end);

            start.y = center.y - dy;
            end.y = center.y - dy;

            AddLine(pattern, start, end);

            dy += 2 * triangleHeight;
        }
    }

    cl::PathsD HexPattern(const cl::RectD &bounds, const double angle, const double edgeLength) {
        if (bounds.right <= bounds.left) {
            throw std::invalid_argument("bounds must have a positive width");
        }

        if (bounds.bottom <= bounds.top) {
            throw std::invalid_argument("bounds must have a positive height");
        }

        if (edgeLength <= 0) {
            throw std::invalid_argument("edgeLength must be positive");
        }

        cl::PathsD pattern{};

        const cl::PointD center{FrameCenter(bounds)};

        const double radius{SafeRadius(bounds)};
        const double triangleHeight{std::sqrt(3) * edgeLength / 2};

        double dx{-edgeLength / 2};

        AddHorizontalLines(pattern, edgeLength, center, radius, dx, triangleHeight);

        dx = 5 * edgeLength / 2;

        while (dx <= radius) {
            AddHorizontalLines(pattern, edgeLength, center, radius, dx, triangleHeight);
            AddHorizontalLines(pattern, edgeLength, center, radius, -dx - edgeLength, triangleHeight);

            dx += 3 * edgeLength;
        }

        dx = edgeLength;

        while (dx <= radius) {
            AddLine(
                pattern,
                {center.x + dx, center.y},
                {center.x + (dx + edgeLength), center.y}
            );

            AddHorizontalLines(pattern, edgeLength, center, radius, dx, 2 * triangleHeight);

            AddLine(
                pattern,
                {center.x - dx - edgeLength, center.y},
                {center.x - dx, center.y}
            );

            AddHorizontalLines(pattern, edgeLength, center, radius, -dx - edgeLength, 2 * triangleHeight);

            dx += 3 * edgeLength;
        }

        cl::ClipperD clipper{};

        clipper.AddOpenSubject(pattern);
        clipper.AddOpenSubject(RotatePattern(pattern, center, -std::numbers::pi / 3));
        clipper.AddOpenSubject(RotatePattern(pattern, center, +std::numbers::pi / 3));

        cl::PathsD closedParts{};
        cl::PathsD openParts{};

        clipper.Execute(cl::ClipType::Union, cl::FillRule::NonZero, closedParts, openParts);

        const cl::PathsD rotatedPattern{RotatePattern(openParts, center, angle)};

        return cl::RectClipLines(bounds, rotatedPattern);
    }

    /**
     * @brief Calculates the next coordinate jump for the rectangular spiral generation.
     * * @note Marked as constexpr as it is a pure mathematical helper independent of
     * third-party library types.
     * * @param value The current directional offset.
     * @param delta The base arm spacing.
     * @return The newly calculated offset.
     */
    constexpr double UpdateJumpSize(const double value, const double delta) {
        if (value > 0) {
            return value + 2 * delta;
        }
        if (value < 0) {
            return value - 2 * delta;
        }
        return 0;
    }

    cl::PathsD SpiralPattern(const cl::RectD& bounds, const double angle, const double distance) {
        if (bounds.right <= bounds.left) {
            throw std::invalid_argument("bounds must have a positive width");
        }

        if (bounds.bottom <= bounds.top) {
            throw std::invalid_argument("bounds must have a positive height");
        }

        if (distance <= 0) {
            throw std::invalid_argument("distance must be positive");
        }

        double dx[4]{distance, 0, -2 * distance, 0};
        double dy[4]{0, distance, 0, -2 * distance};

        const cl::PointD center{FrameCenter(bounds)};

        const double radius{SafeRadius(bounds)};

        cl::PathsD pattern{};
        cl::PathD spiral{};
        double x{center.x};
        double y{center.y};

        for (size_t i{0}; std::abs(x - center.x) <= radius || std::abs(y - center.y) <= radius; i = (i + 1) % 4) {
            spiral.emplace_back(x, y);

            x += dx[i];
            y += dy[i];

            dx[i] = UpdateJumpSize(dx[i], distance);
            dy[i] = UpdateJumpSize(dy[i], distance);
        }

        pattern.push_back(spiral);

        pattern = RotatePattern(pattern, center, angle);

        return cl::RectClipLines(bounds, pattern);
    }
} // namespace Pattern
