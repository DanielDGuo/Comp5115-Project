#ifndef MULTIPHASE_H
#define MULTIPHASE_H

#include <math.h>
#include <stdlib.h>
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

float* Under(float phasesA[NUM_PHASES], float phasesB[NUM_PHASES]);
float* Over(float phasesA[NUM_PHASES], float phasesB[NUM_PHASES]);
float* SingleUnder(float* a, float b, int phaseIndexB);
float* Contact(float SDF_A, float SDF_B, int phaseIndexA, int phaseIndexB, float contactCoefficient);
float* ContactSmooth(float SDF_A, float SDF_B, int phaseIndexA, int phaseIndexB, float smoothRadius, float contactCoefficient);

float* MultiphaseIntersection(float phaseA[NUM_PHASES], float SDF_B);
float* MultiphaseDifference(float phaseA[NUM_PHASES], float SDF_B);
float* PhaseChange(float phaseA[NUM_PHASES], float SDF_B, int phaseIndexA, int phaseIndexB);

#endif // MULTIPHASE_H