#include "multiphase.h"
#include "multiphase_examples.h"
#include "sdf_primitives.h"

#include <math.h>
#include <stdlib.h>
#include <cglm/cglm.h>

float *ExampleMultiphaseSetup(vec2 point){
    float circle1 = circle(point, (vec2){200.0f, 150.0f}, 80.0f);
    float box1 = box(point, (vec2){300.0f, 300.0f}, 200.0f, 160.0f);
    float capsule1 = capsule(point, (vec2){200.0f, 200.0f}, (vec2){300.0f, 150.0f}, 32.0f);
    float slab1 = slab(point, (vec2){200.0f, 450.0f}, (vec2){0.6f, 0.8f}, 50.0f);

    // Multiphase Leaf Nodes
    float *circlePhase = SetPhase(circle1, 0);
    float *boxPhase = SetPhase(box1, 1);
    float *capsulePhase = SetPhase(capsule1, 2);
    float *slabPhase = SetPhase(slab1, 3);

    float *slabOverBox = Over(boxPhase, slabPhase);
    float *sphereContactCircle = Under(circlePhase, capsulePhase);
    float *phases = Over(sphereContactCircle, slabOverBox);

    free(circlePhase);
    free(boxPhase);
    free(capsulePhase);
    free(slabPhase);
    free(slabOverBox);
    free(sphereContactCircle);
    return phases;
}