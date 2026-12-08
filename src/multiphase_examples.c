#include "multiphase.h"
#include "multiphase_examples.h"
#include "sdf_primitives.h"

#include <stdlib.h>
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

static const PhaseColours ICE_CONE_PHASE_COLOURS = {
    {123, 63, 0},
    {226, 143, 143},
    {255, 230, 179},
    {226, 199, 121},
    {0,0,0},
    {0,0,0},
    {0,0,0}
};

static const PhaseColours HOURGLASS_PHASE_COLOURS = {
    {133, 94, 66},
    {157, 163, 166},
    {252, 225, 102},
    {255,0,0},
    {255,0,0},
    {255,0,0}
};

const PhaseColours *GetPhaseColours(PhaseColourPalette palette)
{
    switch (palette)
    {
    case Grayscale:
        return &GRAYSCALE_PHASE_COLOURS;
    case Neapolitan:
        return &ICE_CONE_PHASE_COLOURS;
    case SandTimer:
        return &HOURGLASS_PHASE_COLOURS;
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
    float OverCircle1 = circle(point, (vec2){150.0f, 150.0f}, 80.0f);
    float OverCircle2 = circle(point, (vec2){150.0f, 200.0f}, 80.0f);

    float PhaseChangeCircle1 = circle(point, (vec2){350.0f, 150.0f}, 80.0f);
    float PhaseChangeCircle2 = circle(point, (vec2){350.0f, 200.0f}, 80.0f);

    float ContactCircle1 = circle(point, (vec2){550.0f, 150.0f}, 80.0f);
    float ContactCircle2 = circle(point, (vec2){550.0f, 200.0f}, 80.0f);

    float SUCircle1 = circle(point, (vec2){750.0f, 150.0f}, 80.0f);
    float SUCircle2 = circle(point, (vec2){750.0f, 300.0f}, 80.0f);
    float SUResult = SmoothUnion(SUCircle1, SUCircle2, 20.0f);

    float SDCircle1 = circle(point, (vec2){950.0f, 150.0f}, 80.0f);
    float SDCircle2 = circle(point, (vec2){950.0f, 300.0f}, 80.0f);
    float SDResult = SmoothDifference(SDCircle1, SDCircle2, 20.0f);

    float OffsetCircle = circle(point, (vec2){1150.0f, 150.0f}, 80.0f);
    float OffsetResult = Offset(OffsetCircle, 20.0f);

    float SmoothContactCircle1 = circle(point, (vec2){1350.0f, 150.0f}, 80.0f);
    float SmoothContactCircle2 = circle(point, (vec2){1350.0f, 200.0f}, 80.0f);

    // Phase setup
    float *OverCircle1Phase = SetPhase(OverCircle1, 0);
    float *OverCircle2Phase = SetPhase(OverCircle2, 1);

    // Only one phase is changed, the other remains unchanged as it is unneeded for the phase change operation
    float *PhaseChangeCircle1Phase = SetPhase(PhaseChangeCircle1, 2);


    float *OverResult = Over(OverCircle1Phase, OverCircle2Phase);
    float *PhaseChangeResult = PhaseChange(PhaseChangeCircle1Phase, PhaseChangeCircle2, 2, 3);
    float *ContactResult = Contact(ContactCircle1, ContactCircle2, 4, 5, 0.8);
    float *SUResultPhase = SetPhase(SUResult, 3);
    float *SDResultPhase = SetPhase(SDResult, 3);
    float *OffsetResultPhase = SetPhase(OffsetResult, 3);
    float *SmoothContactResult = ContactSmooth(SmoothContactCircle1, SmoothContactCircle2, 4, 5, 5.0f, 0.8);

    float *phases = Over(Over(Over(OverResult, SmoothContactResult), Over(PhaseChangeResult, ContactResult)), Over(SUResultPhase, Over(SDResultPhase, OffsetResultPhase)));

    free(OverCircle1Phase);
    free(OverCircle2Phase);
    free(PhaseChangeCircle1Phase);
    free(SUResultPhase);
    free(SDResultPhase);
    free(OffsetResultPhase);
    free(OverResult);
    free(PhaseChangeResult);
    free(ContactResult);
    free(SmoothContactResult);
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

float *IceCone(vec2 point)
{
    float ChocolateScoop = circle(point, (vec2){400.0f, 400.0f}, 80.0f);
    float StrawberryScoop = circle(point, (vec2){450.0f, 300.0f}, 80.0f);
    float VanillaScoop = circle(point, (vec2){500.0f, 400.0f}, 80.0f);

    float *ChocolateScoopPhase = SetPhase(ChocolateScoop, 0);
    float *StrawberryScoopPhase = SetPhase(StrawberryScoop, 1);
    float *VanillaScoopPhase = SetPhase(VanillaScoop, 2);

    float *IceCreamBase = Contact(ChocolateScoop, VanillaScoop, 0, 2, 0.2f);
    float *IceCream = Over(IceCreamBase, StrawberryScoopPhase);

    
    vec2 cone_vertices[3] = {
        {325.0f, 400.0f},
        {575.0f, 400.0f},
        {450.0f, 800.0f}
    };
    float cone = ngon(point, cone_vertices, 3);
    float *ConePhase = SetPhase(cone, 3);

    float *phases = Under(IceCream, ConePhase);

    free(ChocolateScoopPhase);
    free(StrawberryScoopPhase);
    free(VanillaScoopPhase);
    free(IceCreamBase);
    free(IceCream);
    free(ConePhase);
    return phases;
}

float *Hourglass(vec2 point)
{
    float TopDisc = capsule(point, (vec2){400.0f, 300.0f}, (vec2){700.0f, 300.0f}, 20.0f);
    float BottomDisc = capsule(point, (vec2){400.0f, 700.0f}, (vec2){700.0f, 700.0f}, 20.0f);

    float Discs = Union(TopDisc, BottomDisc);

    float Rod1 = capsule(point, (vec2){400.0f, 275.0f}, (vec2){400.0f, 725.0f}, 5.0f);
    float Rod2 = capsule(point, (vec2){700.0f, 275.0f}, (vec2){700.0f, 725.0f}, 5.0f);

    float Rods = Union(Rod1, Rod2);

    float HourglassWood = Union(Discs, Rods);
    float *HourglassWoodPhase = SetPhase(HourglassWood, 0);


    float bulb1 = circle(point, (vec2){550.0f, 300.0f}, 150.0f);
    float bulb2 = circle(point, (vec2){550.0f, 700.0f}, 150.0f);

    float hourglassBoundingBox = box(point, (vec2){550.0f, 500.0f}, 300.0f, 400.0f);

    float Bulbs = Intersection(SmoothUnion(bulb1, bulb2, 52.0f), hourglassBoundingBox);
    float *BulbsPhase = SetPhase(Bulbs, 1);


    float Sand1 = ngon(point, (vec2[]){{400.0f, 725.0f}, {550.0f, 600.0f}, {700.0f, 725.0f}}, 3);
    float *SandBulbs = PhaseChange(BulbsPhase, Sand1, 1, 2);

    float *phases = Over(SandBulbs, HourglassWoodPhase);

    return phases;
}