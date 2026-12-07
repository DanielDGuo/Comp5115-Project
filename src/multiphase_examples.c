#include "multiphase.h"
#include "multiphase_examples.h"
#include "sdf_primitives.h"

#include <stdlib.h>
#include <string.h>
#include <cglm/cglm.h>

static const PhaseColours DEFAULT_PHASE_COLOURS = {
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {0, 0, 0}
};

static const PhaseColours GRAYSCALE_PHASE_COLOURS = {
    {32, 32, 32},
    {64, 64, 64},
    {96, 96, 96},
    {128, 128, 128},
    {160, 160, 160},
    {192, 192, 192},
    {224, 224, 224}
};

const PhaseColours *GetPhaseColours(PhaseColourPalette palette)
{
    switch (palette)
    {
    case Grayscale:
        return &GRAYSCALE_PHASE_COLOURS;
    case Default:
    default:
        return &DEFAULT_PHASE_COLOURS;
    }
}

float *ExampleMultiphaseSetup(vec2 point)
{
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

float *CircleOperations(vec2 point)
{
    // SDF definitions
    float OverCircle1 = circle(point, (vec2){500.0f, 400.0f}, 80.0f);
    float OverCircle2 = circle(point, (vec2){500.0f, 500.0f}, 80.0f);

    float PhaseChangeCircle1 = circle(point, (vec2){700.0f, 400.0f}, 80.0f);
    float PhaseChangeCircle2 = circle(point, (vec2){700.0f, 500.0f}, 80.0f);

    float ContactCircle1 = circle(point, (vec2){900.0f, 400.0f}, 80.0f);
    float ContactCircle2 = circle(point, (vec2){900.0f, 500.0f}, 80.0f);

    // Phase setup
    float *OverCircle1Phase = SetPhase(OverCircle1, 0);
    float *OverCircle2Phase = SetPhase(OverCircle2, 1);

    // Only one phase is changed, the other remains unchanged as it is unneeded for the phase change operation
    float *PhaseChangeCircle1Phase = SetPhase(PhaseChangeCircle1, 2);

    float *ContactCircle1Phase = SetPhase(ContactCircle1, 4);
    float *ContactCircle2Phase = SetPhase(ContactCircle2, 5);

    float *OverResult = Over(OverCircle1Phase, OverCircle2Phase);
    float *PhaseChangeResult = PhaseChange(PhaseChangeCircle1Phase, PhaseChangeCircle2, 2, 3);
    float *ContactResult = Contact(ContactCircle1, ContactCircle2, 4, 5, 0.728f);

    float *PhaseChangeUnderContact = Under(PhaseChangeResult, ContactResult);
    float *phases = Over(OverResult, PhaseChangeUnderContact);

    free(OverCircle1Phase);
    free(OverCircle2Phase);
    free(PhaseChangeCircle1Phase);
    free(ContactCircle1Phase);
    free(ContactCircle2Phase);
    free(OverResult);
    free(PhaseChangeResult);
    free(PhaseChangeUnderContact);
    free(ContactResult);
    return phases;
}

float *SinglePhaseExample(vec2 point)
{
    float circle1 = circle(point, (vec2){450.0f, 400.0f}, 80.0f);
    float box1 = box(point, (vec2){500.0f, 500.0f}, 200.0f, 160.0f);
    float capsule1 = capsule(point, (vec2){450.0f, 450.0f}, (vec2){550.0f, 400.0f}, 32.0f);
    float slab1 = slab(point, (vec2){400.0f, 650.0f}, (vec2){0.6f, 0.8f}, 50.0f);

    // Multiphase Leaf Nodes
    float intersection1 = Intersection(box1, slab1);
    float union1 = Union(capsule1, circle1);
    float SDFUnion = Union(intersection1, union1);

    float *phases = SetPhase(SDFUnion, 0);

    return phases;
}
float *SinglePhaseUnionExample(vec2 point)
{
    float circle1 = circle(point, (vec2){450.0f, 400.0f}, 80.0f);
    float box1 = box(point, (vec2){500.0f, 500.0f}, 200.0f, 160.0f);
    float capsule1 = capsule(point, (vec2){450.0f, 450.0f}, (vec2){550.0f, 400.0f}, 32.0f);
    float slab1 = slab(point, (vec2){400.0f, 650.0f}, (vec2){0.6f, 0.8f}, 50.0f);

    // Multiphase Leaf Nodes
    float intersection1 = Union(box1, slab1);
    float union1 = Union(capsule1, circle1);
    float SDFUnion = Union(intersection1, union1);

    float *phases = SetPhase(SDFUnion, 0);

    return phases;
}
float *OtherShapes(vec2 point)
{
    vec2 vertices[5] = {
        {300.0f, 300.0f},
        {400.0f, 250.0f},
        {500.0f, 300.0f},
        {450.0f, 400.0f},
        {350.0f, 400.0f}
    };

    float ngon1 = ngon(point, vertices, 5);
    float *phases = SetPhase(ngon1, 0);

    return phases;
}