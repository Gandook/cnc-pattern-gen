//
// Created by Mehrad Zamani on 2/25/2026.
//

#ifndef CLIPPERPRACTICE_PATTERN_H
#define CLIPPERPRACTICE_PATTERN_H

#include "clipper2/clipper.h"

namespace cl = Clipper2Lib;

namespace Pattern {
    /**
     * @brief Rotates a single 2D point around a given center point by a specified angle.
     * * @param pt The original point to be rotated.
     * @param center The center point of rotation.
     * @param theta The rotation angle in radians.
     * @return The newly calculated rotated point.
     */
    cl::PointD RotatePoint(cl::PointD pt, cl::PointD center, double theta);

    /**
     * @brief Rotates an entire Clipper2 path pattern around a center point.
     * * @param pattern The collection of paths to rotate.
     * @param center The center point of rotation.
     * @param angle The rotation angle in radians.
     * @return A new PathsD object containing the rotated geometry.
     */
    cl::PathsD RotatePattern(const cl::PathsD& pattern, cl::PointD center, double angle);

    /**
     * @brief Generates a pattern of parallel lines within the given bounds.
     * * @param bounds The bounding box that will clip the pattern.
     * @param angle The angle of the lines in radians.
     * @param distance The perpendicular distance between adjacent lines.
     * @return The clipped parallel lines forming the pattern.
     * @throw std::invalid_argument If bounds are invalid or distance is non-positive.
     */
    cl::PathsD LinePattern(const cl::RectD& bounds, double angle, double distance);

    /**
     * @brief Generates a rectilinear (grid) pattern within the specified bounds.
     * * @param bounds The bounding box that will clip the pattern.
     * @param angle The rotation angle of the entire grid in radians.
     * @param cellWidth The width of each individual grid cell.
     * @param cellHeight The height of each individual grid cell.
     * @return The generated rectilinear grid as open paths.
     * @throw std::invalid_argument If bounds or cell dimensions are invalid.
     */
    cl::PathsD RectPattern(const cl::RectD& bounds, double angle, double cellWidth, double cellHeight);

    /**
     * @brief Generates a honeycomb (hexagonal) pattern within the given bounds.
     * * @param bounds The bounding box that will clip the pattern.
     * @param angle The overall rotation angle of the honeycomb in radians.
     * @param edgeLength The length of each individual hexagon edge.
     * @return The clipped hexagonal grid as open paths.
     * @throw std::invalid_argument If bounds or edge length are invalid.
     */
    cl::PathsD HexPattern(const cl::RectD& bounds, double angle, double edgeLength);

    /**
     * @brief Generates a rectangular spiral pattern originating from the center of the bounds.
     * * @param bounds The bounding box that will clip the pattern.
     * @param angle The overall rotation angle of the spiral in radians.
     * @param distance The spacing between successive arms of the spiral.
     * @return The clipped rectangular spiral path.
     * @throw std::invalid_argument If bounds or distance are invalid.
     */
    cl::PathsD SpiralPattern(const cl::RectD& bounds, double angle, double distance);
} // namespace Pattern

#endif //CLIPPERPRACTICE_PATTERN_H