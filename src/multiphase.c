#include "sdf_primitives.h"
#include "multiphase.h"

#include <stdlib.h>

//signed distance to closest phase
float MinPhase(float phases[NUM_PHASES]) {
    float min = phases[0]; // Start with the first phase as the minimum
    
    for (int i = 1; i < NUM_PHASES; i++) {
        if (phases[i] < min) {
            min = phases[i]; // Update min if a smaller value is found
        }
    }
    return min;
}

//signed distance to closest phase
int MinPhaseIndex(float phases[NUM_PHASES]) {
    float min = phases[0]; // Start with the first phase as the minimum
    int minIndex = 0;
    
    for (int i = 1; i < NUM_PHASES; i++) {
        if (phases[i] < min) {
            min = phases[i];
            minIndex = i;
        }
    }
    return minIndex;
}

//get distance to a specific phase by index
float DistanceToPhase(float phases[NUM_PHASES], int phaseIndex) {
    if (phaseIndex < 0 || phaseIndex >= NUM_PHASES) {
        // Handle invalid index, return a large value or an error code
        return INFINITY; // or some other appropriate value
    }
    return phases[phaseIndex];
}

float* SetPhase(float sdf, int phaseIndex) {
    float *phases = malloc(NUM_PHASES * sizeof(float)); // Initialize all phases to a large value
    for (int i = 0; i < NUM_PHASES; i++) {
        phases[i] = INFINITY;
    }
    if (phaseIndex >= 0 && phaseIndex < NUM_PHASES) {
        phases[phaseIndex] = sdf; // Set the specified phase to the given sdf value
    }
    return phases;
}

float* GetPhase(float phases[NUM_PHASES], int phaseIndex) {
    return SetPhase(phases[phaseIndex], phaseIndex);
}


float* RemovePhase(float phases[NUM_PHASES], int phaseIndex) {
    phases[phaseIndex] = INFINITY; // Set the specified phase to a large value (effectively removing it)
    return phases;
}

float* ShrinkPhases(float phases[NUM_PHASES], float r) {
    for (int i = 0; i < NUM_PHASES; i++) {
        phases[i] += r; // Increase the distance to each phase by r
    }
    return phases;
}


//MULTIPHASE OPERATORS

//Under operation: B is under A
float* Under(float phasesA[NUM_PHASES], float phasesB[NUM_PHASES]) {
    float o[NUM_PHASES];
    for (int i = 0; i < NUM_PHASES; i++) {
        o[i] = INFINITY;
    }

    for (int i = 0; i < NUM_PHASES; i++) {
        for (int j = 0; j < NUM_PHASES; j++) {
            if (i != j) {
                o[i] = fminf(o[i], phasesA[j]); // Minimum distance in every other phase
            }
        }
    }

    float minAB[NUM_PHASES];
    for (int i = 0; i < NUM_PHASES; i++) {
        minAB[i] = fmin(phasesA[i], phasesB[i]); // Take the minimum distance for each phase
    }
    
    float *result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = fmax(-o[i], minAB[i]); // Take the maximum distance for each phase
    }

    return result;
}

//Single phase Under
float* SingleUnder(float* a, float b, int phaseIndexB) {
    float* phaseB = SetPhase(b, phaseIndexB);
    float* result = Under(a, phaseB);
    free(phaseB);
    return result;
}

//Over operation: B is over A
float* Over(float phasesA[NUM_PHASES], float phasesB[NUM_PHASES]) {
    return Under(phasesB, phasesA); // Over operation is the inverse of Under
}

//contact between two phases
float* Contact(float SDF_A, float SDF_B, int phaseIndexA, int phaseIndexB, float contactCoefficient) {
    // Separation field
    float s = SDF_A * contactCoefficient - SDF_B * (1. - contactCoefficient);

    float* result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = INFINITY;
    }
    result[phaseIndexA] = fmaxf(SDF_A, s);
    result[phaseIndexB] = fmaxf(SDF_B, -s);
    
    return result;
}

//contact between two phases with smooth union
float* ContactSmooth(float SDF_A, float SDF_B, int phaseIndexA, int phaseIndexB, float smoothRadius, float contactCoefficient) {
    // Separation field
    float s = SDF_A * contactCoefficient - SDF_B * (1. - contactCoefficient);

    // Smooth union instead of working with SDF_A and SDF_B directly
    float u = SmoothUnion(SDF_A, SDF_B, smoothRadius);

    float* result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = INFINITY;
    }
    result[phaseIndexA] = fmaxf(u, s);
    result[phaseIndexB] = fmaxf(u, -s);
    
    return result;
}

//HYBRID OPERATORS BETWEEN SDF AND MULTIPHASE
float* MultiphaseIntersection(float phaseA[NUM_PHASES], float SDF_B) {
    float *result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = fmaxf(phaseA[i], SDF_B);
    }
    return result;
}

float* MultiphaseDifference(float phaseA[NUM_PHASES], float SDF_B) {
    float *result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = fmax(phaseA[i], -SDF_B);
    }
    return result;
}

float* PhaseChange(float phaseA[NUM_PHASES], float SDF_B, int phaseIndexA, int phaseIndexB) {
    float *result = malloc(NUM_PHASES * sizeof(float));
    for (int i = 0; i < NUM_PHASES; i++) {
        result[i] = phaseA[i];
    }
    // Remove the region from phase phaseIndexA
    result[phaseIndexA] = Difference(phaseA[phaseIndexA], SDF_B);
    // Add the intersection of phase phaseIndexA and the region to phase phaseIndexB
    float intersection = Intersection(phaseA[phaseIndexA], SDF_B);
    result[phaseIndexB] = Union(phaseA[phaseIndexB], intersection);
    return result;
}