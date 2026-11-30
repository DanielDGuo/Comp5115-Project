#include "sdf_primitives.h"
#include "multiphase.h"

//signed distance to closest phase
float MinPhase(float phases[NUM_PHASES]) {
    int min = phases[0]; // Assume the first element is the smallest
    
    for (int i = 1; i < NUM_PHASES; i++) {
        if (phases[i] < min) {
            min = phases[i]; // Update min if a smaller value is found
        }
    }
    return min;
}

//signed distance to closest phase
int MinPhaseIndex(float phases[NUM_PHASES]) {
    int min = phases[0]; // Assume the first element is the smallest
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


//Multiphase operations