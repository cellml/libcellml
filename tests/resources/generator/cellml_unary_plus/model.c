/* The content of this file was generated using the C profile of libCellML 0.7.2. */

#include "model.h"

#include <math.h>
#include <stdlib.h>

const char VERSION[] = "0.8.1";
const char LIBCELLML_VERSION[] = "0.7.2";

const size_t STATE_COUNT = 1;
const size_t CONSTANT_COUNT = 1;
const size_t COMPUTED_CONSTANT_COUNT = 0;
const size_t ALGEBRAIC_VARIABLE_COUNT = 13;

const VariableInfo VOI_INFO = {"t", "dimensionless", "c"};

const VariableInfo STATE_INFO[] = {
    {"x", "dimensionless", "c"}
};

const VariableInfo CONSTANT_INFO[] = {
    {"x0", "dimensionless", "c"}
};

const VariableInfo COMPUTED_CONSTANT_INFO[] = {
};

const VariableInfo ALGEBRAIC_VARIABLE_INFO[] = {
    {"x1", "dimensionless", "c"},
    {"x2", "dimensionless", "c"},
    {"x3", "dimensionless", "c"},
    {"x4", "dimensionless", "c"},
    {"x5", "dimensionless", "c"},
    {"x6", "dimensionless", "c"},
    {"x7", "dimensionless", "c"},
    {"x8", "dimensionless", "c"},
    {"x9", "dimensionless", "c"},
    {"x10", "dimensionless", "c"},
    {"x11", "dimensionless", "c"},
    {"x12", "dimensionless", "c"},
    {"x13", "dimensionless", "c"}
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
    states[0] = 0.0;
    constants[0] = 3.0;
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
    algebraicVariables[0] = voi*(voi+constants[0]);
    algebraicVariables[1] = voi-(voi+constants[0]);
    algebraicVariables[2] = voi/(voi+constants[0]);
    algebraicVariables[3] = ((voi > 5.5) || constants[0]) && constants[0];
    algebraicVariables[4] = (voi > 5.5)*constants[0];
    algebraicVariables[5] = (voi+constants[0])*voi;
    algebraicVariables[6] = voi/(voi*constants[0]);
    algebraicVariables[7] = voi+(voi > 5.5);
    algebraicVariables[8] = -(voi+constants[0]);
    algebraicVariables[9] = -voi*constants[0];
    algebraicVariables[10] = voi-(-constants[0]);
    algebraicVariables[11] = pow(constants[0], 1.0/(voi+constants[0]));
    algebraicVariables[12] = constants[0] || ((voi > 5.5) && constants[0]);
}
