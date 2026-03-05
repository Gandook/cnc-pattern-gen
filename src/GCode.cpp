//
// Created by Mehrad Zamani on 3/1/2026.
//

#include "GCode.h"
#include <iomanip>
#include <fstream>
#include <stdexcept>

namespace {
    constexpr double kBoringDepth{3};
    constexpr double kSafeHeight{20};
    constexpr double kSpindleSpeed{14000};
    constexpr double kVerticalFRate{250};
    constexpr double kCuttingFRate{800};
} // namespace

namespace GCode {
    void GenerateOpenPath(const cl::PathD& path, std::ostream& out) {
        if (path.empty()) {
            return;
        }

        out << "G00 X" << path.at(0).x << " Y" << path.at(0).y << std::endl;
        out << "G00 Z1" << std::endl;
        out << "G01 Z-" << kBoringDepth << " F" << kVerticalFRate << std::endl;

        for (size_t i{1}; i < path.size(); ++i) {
            out << "G01 X" << path.at(i).x << " Y" << path.at(i).y << " F" << kCuttingFRate << std::endl;
        }

        out << "G01 Z1 F" << kVerticalFRate << std::endl;
        out << "G00 Z20" << std::endl;
    }

    void GenerateClosedPath(const cl::PathD& path, std::ostream& out) {
        if (path.empty()) {
            return;
        }

        cl::PathD modifiedPath{path};
        modifiedPath.push_back(modifiedPath.at(0));

        GenerateOpenPath(modifiedPath, out);
    }

    void GeneratePolygons(const cl::PathsD& polygons, std::ostream& out) {
        for (const auto& polygon : polygons) {
            GenerateClosedPath(polygon, out);
        }
    }

    void GeneratePatterns(const cl::PathsD& patterns, std::ostream& out) {
        for (const auto& pattern : patterns) {
            GenerateOpenPath(pattern, out);
        }
    }

    void Generate(const cl::PathsD& polygons, const cl::PathsD& patterns, const fs::path& outputPath) {
        if (const fs::path outputDir{outputPath.parent_path()}; !outputDir.empty() && !fs::exists(outputDir)) {
            fs::create_directories(outputDir);
        }

        std::ofstream out{outputPath};
        if (!out) {
            throw std::runtime_error("Could not open file for writing: " + outputPath.string());
        }

        out << std::fixed << std::setprecision(3);

        out << "G21 G90 G94" << std::endl;
        out << "G00 Z" << kSafeHeight << std::endl;
        out << "M3 S" << kSpindleSpeed << std::endl;

        GeneratePolygons(polygons, out);
        GeneratePatterns(patterns, out);

        out << "M5 M2" << std::endl;

        out.close();
    }
} // namespace GCode