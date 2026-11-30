#ifndef MULTIPHASE_H
#define MULTIPHASE_H

#include <cglm/cglm.h>

#define NUM_PHASES 7
#define PHASE_COLOURS { {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 0, 255}, {0, 255, 255}, {0, 0, 0} }

float MinPhase(float phases[NUM_PHASES]);
int MinPhaseIndex(float phases[NUM_PHASES]);
float DistanceToPhase(float phases[NUM_PHASES], int phaseIndex);
float* SetPhase(float sdf, int phaseIndex);
float* GetPhase(float phases[NUM_PHASES], int phaseIndex);
float* RemovePhase(float phases[NUM_PHASES], int phaseIndex);
float* ShrinkPhases(float phases[NUM_PHASES], float r);
#endif // MULTIPHASE_H