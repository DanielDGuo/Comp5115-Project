#ifndef SDF_PRIMITIVES_H
#define SDF_PRIMITIVES_H

#include <cglm/cglm.h>

float circle(vec2 point, vec2 center, float radius);
float box(vec2 point, vec2 center, float width, float height);
float slab(vec2 point, vec2 center, vec2 normal, float thickness);
float capsule(vec2 point, vec2 seg_a, vec2 seg_b, float radius);
float ngon(vec2 point, const vec2 *vertices, int num_vertices);

float Union(float a, float b);
float TernaryUnion(float a, float b, float c);
float Intersection(float a, float b);
float Difference(float a, float b);
float SmoothUnion(float a, float b, float radius);
float SmoothDifference(float a, float b, float radius);
float Offset(float a, float offset);
#endif
