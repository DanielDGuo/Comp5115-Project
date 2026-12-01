#include <cglm/cglm.h>
#include <math.h>

//Shapes
float circle(vec2 point, vec2 center, float radius) {
    vec2 delta;
    glm_vec2_sub(point, center, delta);
    return glm_vec2_norm(delta) - radius;
}

float box(vec2 point, vec2 center, float width, float height) {
    float qx = fabsf(point[0] - center[0]) - width / 2.0f;
    float qy = fabsf(point[1] - center[1]) - height / 2.0f;

    float ox = fmaxf(qx, 0.0f);
    float oy = fmaxf(qy, 0.0f);

    float outside = sqrtf(ox * ox + oy * oy);
    float inside = fminf(fmaxf(qx, qy), 0.0f);

    return outside + inside;
}

float slab(vec2 point, vec2 center, vec2 normal, float thickness) {
    vec2 delta;
    glm_vec2_sub(point, center, delta);

    vec2 normalized;
    glm_vec2_normalize_to(normal, normalized);

    return fabsf(glm_vec2_dot(delta, normalized)) - thickness / 2.0f;
}

float capsule(vec2 point, vec2 point_a, vec2 point_b, float radius) {
    vec2 pa;
    glm_vec2_sub(point, point_a, pa);

    vec2 ba;
    glm_vec2_sub(point_b, point_a, ba);
    
    float h = glm_clamp(glm_vec2_dot(pa, ba) / glm_vec2_dot(ba, ba), 0.0f, 1.0f);
    
    vec2 ba_h;
    glm_vec2_scale(ba, h, ba_h);

    vec2 pa_ba_h;
    glm_vec2_sub(pa, ba_h, pa_ba_h);

    return glm_vec2_norm(pa_ba_h) - radius;
}

//Basic Operations

float Union(float a, float b) {
    return fminf(a, b);
}

float TernaryUnion(float a, float b, float c) {
    return fminf(fminf(a, b), c);
}

float SmoothUnion(float a, float b, float radius) {
    if (radius <= 0.0f)
        return Union(a, b);

    radius *= 6.0f;
    float h = fmaxf(radius - fabsf(a - b), 0.0f) / radius;
    return Union(a, b) - h * h * h * radius * (1.0f / 6.0f);
}

float Intersection(float a, float b) {
    return fmaxf(a, b);
}

float Difference(float a, float b) {
    return fmaxf(a, -b);
}

float SmoothDifference(float a, float b, float radius) {
    if (radius <= 0.0f)
        return Difference(a, b);

    radius *= 6.0f;
    float h = fmaxf(radius - fabsf(a + b), 0.0f) / radius;
    return Difference(a, b) + h * h * h * radius * (1.0f / 6.0f);
}

float Offset(float a, float offset) {
    return a - offset;
}