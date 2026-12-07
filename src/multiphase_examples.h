#ifndef MULTIPHASE_EXAMPLES_H
#define MULTIPHASE_EXAMPLES_H

#include <cglm/cglm.h>
#include <SDL2/SDL.h>

#include "multiphase.h"

typedef Uint8 PhaseColours[NUM_PHASES][3];

typedef enum {
    Default,
    Grayscale,
    Neapolitan,
    SandTimer
} PhaseColourPalette;

float *ExampleMultiphaseSetup(vec2 point);
float *CircleOperations(vec2 point);
float *SinglePhaseExample(vec2 point);
float *SinglePhaseUnionExample(vec2 point);
float *OtherShapes(vec2 point);
float *IceCone(vec2 point);
float *Hourglass(vec2 point);

const PhaseColours *GetPhaseColours(PhaseColourPalette palette);

#endif // MULTIPHASE_EXAMPLES_H
