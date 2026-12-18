#include "render.h"

TriLerpData trilerp(Point2D point, Triangle tri) {
    Point2D p1 = *tri.a;
    Point2D p2 = *tri.b;
    Point2D p3 = *tri.c;

    float detA = (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
    float u1 = (p2.y - p3.y) * (point.x - p3.x) / detA - (p2.x - p3.x) * (point.y - p3.y) / detA;
    float u2 = (p1.x - p3.x) * (point.y - p3.y) / detA - (p1.y - p3.y) * (point.x - p3.x) / detA;
    float u3 = 1 - u1 - u2;

    return (TriLerpData){ u1, u2, u3 };
}

bool verify_trilerp(TriLerpData tlerp) {
    return 0 <= tlerp.u1 && tlerp.u1 <= 1.0 && 0 <= tlerp.u2 && tlerp.u2 <= 1.0 && 0 <= tlerp.u3 && tlerp.u3 <= 1.0;
}

// Source - https://stackoverflow.com/a/2049593
// Posted by Kornel Kisielewicz, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-17, License - CC BY-SA 4.0
//? Refactored to use existing types

float sign(Triangle tri)
{
    return (tri.a->x - tri.c->x) * (tri.b->y - tri.c->y) - (tri.b->x - tri.c->x) * (tri.a->y - tri.c->y);
}

bool in_bounds(Point2D point, Triangle tri)
{


    float d1, d2, d3;
    bool has_neg, has_pos;

    d1 = sign((Triangle){&point, tri.a, tri.b});
    d2 = sign((Triangle){&point, tri.b, tri.c});
    d3 = sign((Triangle){&point, tri.c, tri.a});

    has_neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    has_pos = (d1 > 0) || (d2 > 0) || (d3 > 0);

    return !(has_neg && has_pos);
}