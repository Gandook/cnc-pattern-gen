#include "clipper2/clipper.h"
#include "src/Pattern.h"
#include "src/GCode.h"
#include <numbers>

namespace cl = Clipper2Lib;

/**
 * @brief Intersects an open pattern with a closed clipping boundary.
 * * Uses Clipper2's Intersection rule to mask open lines (like grids or spirals)
 * against a designated boundary polygon.
 * * @param clip The closed polygon(s) acting as the boundary mask.
 * @param pattern The open paths (e.g., lines, grids) to be clipped.
 * @return The resulting clipped open paths.
 */
cl::PathsD ClipPattern(const cl::PathsD& clip, const cl::PathsD& pattern) {
    cl::PathsD closedParts{};
    cl::PathsD clippedPattern{};

    cl::ClipperD clipper{};

    clipper.AddClip(clip);
    clipper.AddOpenSubject(pattern);

    clipper.Execute(cl::ClipType::Intersection, cl::FillRule::NonZero, closedParts, clippedPattern);

    return clippedPattern;
}

/**
 * @brief Constructs the hardcoded demo geometry for the project.
 * * Generates the base shapes (rectangles, triangle), performs boolean
 * difference operations to create dedicated regions, and fills those
 * regions with various clipped patterns.
 * * @param allPolygons Output parameter for the final closed boundary paths.
 * @param allPatterns Output parameter for the final open internal patterns.
 */
void CreatePolygonsAndPatterns(cl::PathsD& allPolygons, cl::PathsD& allPatterns) {
    const cl::PathD rectangle1{cl::MakePathD<double>({5,12, 53,12, 53,24, 5,24})};
    const cl::PathsD r1{{rectangle1}};
    allPolygons.push_back(rectangle1);

    const cl::PathD rectangle2{cl::MakePathD<double>({16,29, 40.213,-9, 54.483,-1, 29,37})};
    const cl::PathsD r2{{rectangle2}};
    allPolygons.push_back(rectangle2);

    const cl::PathD triangle{cl::MakePathD<double>({8,4, 43,4, 27,21})};
    const cl::PathsD t{{triangle}};
    allPolygons.push_back(triangle);

    const cl::PathsD r1r2{cl::Intersect(r1, r2, cl::FillRule::NonZero)};
    const cl::PathsD r1t{cl::Intersect(r1, t, cl::FillRule::NonZero)};
    const cl::PathsD r2t{cl::Intersect(r2, t, cl::FillRule::NonZero)};

    const cl::PathsD needsRect0{
        cl::Difference(r1, cl::PathsD{rectangle2, triangle}, cl::FillRule::NonZero)
    };
    const cl::PathsD needsHex{
        cl::Difference(r2, cl::PathsD{rectangle1, triangle}, cl::FillRule::NonZero)
    };
    const cl::PathsD needsSpiral{
        cl::Difference(t, cl::PathsD{rectangle1, rectangle2}, cl::FillRule::NonZero)
    };

    const cl::PathsD needsRect90{cl::Difference(r1r2, t, cl::FillRule::NonZero)};
    const cl::PathsD needsRect120{cl::Difference(r1t, r2, cl::FillRule::NonZero)};

    const cl::PathsD needsLine{cl::Intersect(r1r2, t, cl::FillRule::NonZero)};

    const cl::PathsD rect0{
        Pattern::RectPattern(cl::RectD{0, 10, 55, 25}, 0, 2, 1)
    };
    const cl::PathsD rect0Clipped{ClipPattern(needsRect0, rect0)};

    const cl::PathsD hex{
        Pattern::HexPattern(cl::RectD{15, -10, 55, 40}, 0, 2)
    };
    const cl::PathsD hexClipped{ClipPattern(needsHex, hex)};

    const cl::PathsD spiral{
        Pattern::SpiralPattern(cl::RectD{5, 0, 35, 15}, 0, 1)
    };
    const cl::PathsD spiralClipped{ClipPattern(needsSpiral, spiral)};

    const cl::PathsD rect90{
        Pattern::RectPattern(cl::RectD{15, 10, 50, 25}, std::numbers::pi / 2, 2, 1)
    };
    const cl::PathsD rect90Clipped{ClipPattern(needsRect90, rect90)};

    const cl::PathsD rect120{
        Pattern::RectPattern(cl::RectD{15, 10, 30, 20}, 2 * std::numbers::pi / 3, 2, 1)
    };
    const cl::PathsD rect120Clipped{ClipPattern(needsRect120, rect120)};

    const cl::PathsD line{
        Pattern::LinePattern(cl::RectD{20, 10, 40, 25}, std::numbers::pi / 2, 1)
    };
    const cl::PathsD lineClipped{ClipPattern(needsLine, line)};

    cl::PathsD closedParts{};

    cl::ClipperD clipper{};

    clipper.AddOpenSubject(rect0Clipped);
    clipper.AddOpenSubject(hexClipped);
    clipper.AddOpenSubject(spiralClipped);
    clipper.AddOpenSubject(rect90Clipped);
    clipper.AddOpenSubject(rect120Clipped);
    clipper.AddOpenSubject(lineClipped);

    clipper.Execute(cl::ClipType::Union, cl::FillRule::NonZero, closedParts, allPatterns);
}

int main() {
    cl::PathsD allPolygons{};
    cl::PathsD allPatterns{};

    CreatePolygonsAndPatterns(allPolygons, allPatterns);

    try {
        GCode::Generate(allPolygons, allPatterns, "../output/instructions.nc");
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
    }

    return 0;
}