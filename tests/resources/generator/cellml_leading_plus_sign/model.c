/* The content of this file was generated using the C profile of libCellML 0.7.2. */

#include "model.h"

#include <math.h>
#include <stdlib.h>

const char VERSION[] = "0.8.1";
const char LIBCELLML_VERSION[] = "0.7.2";

const size_t STATE_COUNT = 1;
const size_t CONSTANT_COUNT = 1;
const size_t COMPUTED_CONSTANT_COUNT = 1;
const size_t ALGEBRAIC_VARIABLE_COUNT = 4;

const VariableInfo VOI_INFO = {"t", "dimensionless", "c"};

const VariableInfo STATE_INFO[] = {
    {"x", "dimensionless", "c"}
};

const VariableInfo CONSTANT_INFO[] = {
    {"k", "dimensionless", "c"}
};

const VariableInfo COMPUTED_CONSTANT_INFO[] = {
    {"y3", "dimensionless", "c"}
};

const VariableInfo ALGEBRAIC_VARIABLE_INFO[] = {
    {"y1", "dimensionless", "c"},
    {"y2", "dimensionless", "c"},
    {"y4", "dimensionless", "c"},
    {"y5", "dimensionless", "c"}
};

double * createStatesArray()
{
    double *res = (double *) malloc(STATE_COUNT*sizeof(double));

    for (size_t i = 0; i < STATE_COUNT; ++i) {
        res[i] = NAN;
    }

    return res;
}

double * createConstantsArray()
{
    double *res = (double *) malloc(CONSTANT_COUNT*sizeof(double));

    for (size_t i = 0; i < CONSTANT_COUNT; ++i) {
        res[i] = NAN;
    }

    return res;
}

double * createComputedConstantsArray()
{
    double *res = (double *) malloc(COMPUTED_CONSTANT_COUNT*sizeof(double));

    for (size_t i = 0; i < COMPUTED_CONSTANT_COUNT; ++i) {
        res[i] = NAN;
    }

    return res;
}

double * createAlgebraicVariablesArray()
{
    double *res = (double *) malloc(ALGEBRAIC_VARIABLE_COUNT*sizeof(double));

    for (size_t i = 0; i < ALGEBRAIC_VARIABLE_COUNT; ++i) {
        res[i] = NAN;
    }

    return res;
}

void deleteArray(double *array)
{
    free(array);
}

void initialiseArrays(double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    states[0] = 2.0;
    constants[0] = 1.5;
    computedConstants[0] = -2.0;
}

void computeComputedConstants(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
}

void computeRates(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    rates[0] = 1.0;
}

void computeVariables(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    algebraicVariables[0] = voi+2.0;
    algebraicVariables[1] = voi-2.0;
    algebraicVariables[2] = voi+1.5e+3;
    algebraicVariables[3] = constants[0]+voi;
}
