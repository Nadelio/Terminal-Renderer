#include <stdbool.h>

// --- Geometry ---

typedef struct {
    int r, g, b;
} Color24;

typedef struct {
    float x, y;
    Color24 c;
} Point2D;

typedef struct {
    Point2D* a;
    Point2D* b;
    Point2D* c;
} Triangle;

bool in_bounds(Point2D point, Triangle tri);

// --- Trilinear Interpolation ---

typedef struct {
    float u1, u2, u3;
} TriLerpData;

TriLerpData trilerp(Point2D point, Triangle tri);
bool verify_trilerp(TriLerpData);