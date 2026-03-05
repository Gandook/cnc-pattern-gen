//
// Created by Mehrad Zamani on 3/1/2026.
//

#ifndef CLIPPERPRACTICE_GCODE_H
#define CLIPPERPRACTICE_GCODE_H

#include "clipper2/clipper.h"
#include <filesystem>

namespace cl = Clipper2Lib;
namespace fs = std::filesystem;

namespace GCode {
    /**
     * @brief Generates G-code instructions for a single open path (polyline).
     * * This function handles rapid positioning to the start of the path, plunging
     * the tool to the boring depth, executing linear cutting moves along the path,
     * and safely retracting the tool when finished.
     * * @param path The 2D path coordinates to be traced by the tool.
     * @param out The output stream where the G-code strings will be written.
     */
    void GenerateOpenPath(const cl::PathD& path, std::ostream& out);

    /**
     * @brief Generates G-code instructions for a single closed path (polygon).
     * * Automatically closes the shape by duplicating the first point at the end of
     * the sequence before passing it to the open path generator.
     * * @param path The 2D polygon path coordinates to be traced.
     * @param out The output stream where the G-code strings will be written.
     */
    void GenerateClosedPath(const cl::PathD& path, std::ostream& out);

    /**
     * @brief Iterates through a collection of closed polygons and generates G-code for each.
     * * @param polygons The collection of closed paths (e.g., boundaries or cutouts).
     * @param out The output stream where the G-code strings will be written.
     */
    void GeneratePolygons(const cl::PathsD& polygons, std::ostream& out);

    /**
     * @brief Iterates through a collection of open patterns and generates G-code for each.
     * * @param patterns The collection of open paths (e.g., infill lines or honeycomb grids).
     * @param out The output stream where the G-code strings will be written.
     */
    void GeneratePatterns(const cl::PathsD& patterns, std::ostream& out);

    /**
     * @brief Orchestrates the complete generation of a G-code file.
     * * This is the main entry point for the library. It handles directory creation,
     * file initialization, writing the standard CNC header (absolute positioning,
     * units, safe height, spindle start), processing all provided geometry, and
     * appending the machine shutdown footer.
     * * @param polygons The closed boundary shapes to generate.
     * @param patterns The internal open patterns to generate.
     * @param outputPath The destination file path where the .nc/.gcode file will be saved.
     * @throw std::runtime_error If the specified file cannot be opened for writing.
     */
    void Generate(const cl::PathsD& polygons, const cl::PathsD& patterns, const fs::path& outputPath);
} // namespace GCode

#endif //CLIPPERPRACTICE_GCODE_H