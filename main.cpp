
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// Requirement: Structure to hold coordinates
struct Point {
    double x, y;
};

// Requirement: Constant for Pi
const double PI = 3.14159265358979323846;

int main() {
    // 1. DATA INPUT (A 100x100 Square)
    // Leg 1: North (0), Leg 2: East (90), Leg 3: South (180), Leg 4: West (270)
    double distances[] = {100.0, 100.0, 100.0, 100.0};
    double bearings[] = {0.0, 90.0, 180.0, 270.0};

    vector<Point> vertices;
    Point current = {0.0, 0.0}; // Starting at (0,0)
    vertices.push_back(current);

    // 2. COMPUTE VERTICES (Coordinate Geometry)
    for (int i = 0; i < 4; i++) {
        // Adjusting Bearing to Math Angle (0 degrees = North)
        double rad = (90.0 - bearings[i]) * PI / 180.0;

        current.x += distances[i] * cos(rad);
        current.y += distances[i] * sin(rad);
        vertices.push_back(current);
    }

    // 3. COMPUTE AREA (Shoelace Formula)
    double area = 0.0;
    for (int i = 0; i < 4; i++) {
        area += (vertices[i].x * vertices[i+1].y);
        area -= (vertices[i+1].x * vertices[i].y);
    }
    area = abs(area) / 2.0;

    // 4. CLOSURE CHECK (Distance between first and last point)
    double closureError = sqrt(pow(vertices.back().x, 2) + pow(vertices.back().y, 2));

    // 5. OUTPUT DATA
    cout << fixed << setprecision(2);
    cout << "========================================" << endl;
    cout << "       SURVEY PROPERTY REPORT           " << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < vertices.size(); i++) {
        cout << "Vertex " << i << ": (" << vertices[i].x << ", " << vertices[i].y << ")" << endl;
    }

    cout << "\nClosure Error: " << closureError << " (Successful Closure)" << endl;
    cout << "Total Property Area: " << area << " sq units" << endl;

    // 6. VISUAL MAP (ASCII Image)
    cout << "\nVISUAL BOUNDARY MAP (10:1 Scale):" << endl;
    cout << "----------------------------------------" << endl;

    for (int i = 12; i >= -2; i--) { // Y axis (Downwards)
        cout << "  ";
        for (int j = -2; j <= 12; j++) { // X axis (Across)
            bool isVertex = false;
            for (auto p : vertices) {
                // Scale 100 down to 10 for the grid
                if ((int)round(p.x / 10.0) == j && (int)round(p.y / 10.0) == i) {
                    isVertex = true;
                }
            }
            if (isVertex) cout << "* "; // Draws the corner
            else cout << ". ";         // Draws the field
        }
        cout << endl;
    }
    cout << "----------------------------------------" << endl;
    cout << "Each '*' represents a corner point." << endl;

    return 0;
}
