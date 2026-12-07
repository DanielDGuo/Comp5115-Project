#include <cglm/cglm.h>
#include <math.h>
#include <stdbool.h>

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

float ngon(vec2 point, const vec2 *vertices, int num_vertices) {
    if (vertices == NULL || num_vertices <= 2)
        return INFINITY;

    float minimum_distance_squared = INFINITY;
    bool inside = false;

    for (int i = 0, j = num_vertices - 1; i < num_vertices; j = i++) {
        float segment_x = vertices[j][0] - vertices[i][0];
        float segment_y = vertices[j][1] - vertices[i][1];
        float point_x = point[0] - vertices[i][0];
        float point_y = point[1] - vertices[i][1];

        float segment_length_squared = segment_x * segment_x + segment_y * segment_y;
        float h = segment_length_squared > 0.0f
            ? glm_clamp((point_x * segment_x + point_y * segment_y) / segment_length_squared,
                        0.0f, 1.0f)
            : 0.0f;

        float dx = point_x - segment_x * h;
        float dy = point_y - segment_y * h;
        float distance_squared = dx * dx + dy * dy;
        if (distance_squared < minimum_distance_squared)
            minimum_distance_squared = distance_squared;

        bool crosses = (vertices[i][1] > point[1]) != (vertices[j][1] > point[1]);
        if (crosses) {
            float intersection_x = (vertices[j][0] - vertices[i][0])
                * (point[1] - vertices[i][1])
                / (vertices[j][1] - vertices[i][1])
                + vertices[i][0];

            if (point[0] < intersection_x)
                inside = !inside;
        }
    }

    float distance = sqrtf(minimum_distance_squared);
    return inside ? -distance : distance;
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