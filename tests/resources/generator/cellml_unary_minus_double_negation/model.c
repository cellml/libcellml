/* The content of this file was generated using the C profile of libCellML 0.7.2. */

#include "model.h"

#include <math.h>
#include <stdlib.h>

const char VERSION[] = "0.8.1";
const char LIBCELLML_VERSION[] = "0.7.2";

const size_t STATE_COUNT = 1;
const size_t CONSTANT_COUNT = 1;
const size_t COMPUTED_CONSTANT_COUNT = 4;
const size_t ALGEBRAIC_VARIABLE_COUNT = 53;

const VariableInfo VOI_INFO = {"t", "dimensionless", "c"};

const VariableInfo STATE_INFO[] = {
    {"x", "dimensionless", "c"}
};

const VariableInfo CONSTANT_INFO[] = {
    {"x0", "dimensionless", "c"}
};

const VariableInfo COMPUTED_CONSTANT_INFO[] = {
    {"x2", "dimensionless", "c"},
    {"x3", "dimensionless", "c"},
    {"x9", "dimensionless", "c"},
    {"x52", "dimensionless", "c"}
};

const VariableInfo ALGEBRAIC_VARIABLE_INFO[] = {
    {"x1", "dimensionless", "c"},
    {"x4", "dimensionless", "c"},
    {"x5", "dimensionless", "c"},
    {"x6", "dimensionless", "c"},
    {"x7", "dimensionless", "c"},
    {"x8", "dimensionless", "c"},
    {"x10", "dimensionless", "c"},
    {"x11", "dimensionless", "c"},
    {"x12", "dimensionless", "c"},
    {"x13", "dimensionless", "c"},
    {"x14", "dimensionless", "c"},
    {"x15", "dimensionless", "c"},
    {"x16", "dimensionless", "c"},
    {"x17", "dimensionless", "c"},
    {"x18", "dimensionless", "c"},
    {"x19", "dimensionless", "c"},
    {"x20", "dimensionless", "c"},
    {"x21", "dimensionless", "c"},
    {"x22", "dimensionless", "c"},
    {"x23", "dimensionless", "c"},
    {"x24", "dimensionless", "c"},
    {"x25", "dimensionless", "c"},
    {"x26", "dimensionless", "c"},
    {"x27", "dimensionless", "c"},
    {"x28", "dimensionless", "c"},
    {"x29", "dimensionless", "c"},
    {"x30", "dimensionless", "c"},
    {"x31", "dimensionless", "c"},
    {"x32", "dimensionless", "c"},
    {"x33", "dimensionless", "c"},
    {"x34", "dimensionless", "c"},
    {"x35", "dimensionless", "c"},
    {"x36", "dimensionless", "c"},
    {"x37", "dimensionless", "c"},
    {"x38", "dimensionless", "c"},
    {"x39", "dimensionless", "c"},
    {"x40", "dimensionless", "c"},
    {"x41", "dimensionless", "c"},
    {"x42", "dimensionless", "c"},
    {"x43", "dimensionless", "c"},
    {"x44", "dimensionless", "c"},
    {"x45", "dimensionless", "c"},
    {"x46", "dimensionless", "c"},
    {"x47", "dimensionless", "c"},
    {"x48", "dimensionless", "c"},
    {"x49", "dimensionless", "c"},
    {"x50", "dimensionless", "c"},
    {"x51", "dimensionless", "c"},
    {"x53", "dimensionless", "c"},
    {"x54", "dimensionless", "c"},
    {"x55", "dimensionless", "c"},
    {"x56", "dimensionless", "c"},
    {"x57", "dimensionless", "c"}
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
    computedConstants[2] = -3.0;
}

void computeComputedConstants(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    computedConstants[0] = constants[0];
    computedConstants[1] = -constants[0];
    computedConstants[3] = pow(!constants[0], 1.0/constants[0]);
}

void computeRates(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    rates[0] = 1.0;
}

void computeVariables(double voi, double *states, double *rates, double *constants, double *computedConstants, double *algebraicVariables)
{
    algebraicVariables[0] = voi+constants[0];
    algebraicVariables[1] = voi-constants[0];
    algebraicVariables[2] = voi+constants[0];
    algebraicVariables[3] = voi-constants[0];
    algebraicVariables[4] = voi+3.0;
    algebraicVariables[5] = voi-3.0;
    algebraicVariables[6] = voi+(voi+constants[0]);
    algebraicVariables[7] = voi+(voi-constants[0]);
    algebraicVariables[8] = voi+voi*constants[0];
    algebraicVariables[9] = voi+(voi > 5.5);
    algebraicVariables[10] = voi*(voi+constants[0]);
    algebraicVariables[11] = voi/(voi*constants[0]);
    algebraicVariables[12] = (voi-constants[0])*voi;
    algebraicVariables[13] = voi-(voi+constants[0]);
    algebraicVariables[14] = -(voi+constants[0]);
    algebraicVariables[15] = !(voi+constants[0]);
    algebraicVariables[16] = (voi > 5.5) && constants[0];
    algebraicVariables[17] = constants[0]-voi;
    algebraicVariables[18] = voi+((voi > 5.5) && constants[0]);
    algebraicVariables[19] = voi+((voi > 5.5)?constants[0]:1.0);
    algebraicVariables[20] = voi+(voi+constants[0]);
    algebraicVariables[21] = voi+voi*constants[0];
    algebraicVariables[22] = voi*(voi*constants[0]);
    algebraicVariables[23] = voi*(voi/constants[0]);
    algebraicVariables[24] = voi < (voi > 5.5);
    algebraicVariables[25] = (voi > 5.5)?constants[0]:1.0;
    algebraicVariables[26] = voi+constants[0];
    algebraicVariables[27] = sin(voi+constants[0]);
    algebraicVariables[28] = pow(voi+constants[0], voi*constants[0]);
    algebraicVariables[29] = sqrt(voi+constants[0]);
    algebraicVariables[30] = pow(voi+constants[0], 1.0/(voi*constants[0]));
    algebraicVariables[31] = voi*((voi > 5.5) && constants[0]);
    algebraicVariables[32] = voi*!constants[0];
    algebraicVariables[33] = voi*pow(voi, constants[0]);
    algebraicVariables[34] = voi*pow(voi, 1.0/constants[0]);
    algebraicVariables[35] = voi*((voi > 5.5)?constants[0]:1.0);
    algebraicVariables[36] = voi+(voi-constants[0]);
    algebraicVariables[37] = (voi > 5.5) < constants[0];
    algebraicVariables[38] = ((voi > 5.5) && constants[0]) < constants[0];
    algebraicVariables[39] = ((voi > 5.5)?constants[0]:1.0) < constants[0];
    algebraicVariables[40] = voi+constants[0] < voi;
    algebraicVariables[41] = voi < ((voi > 5.5) && constants[0]);
    algebraicVariables[42] = voi < ((voi > 5.5)?constants[0]:1.0);
    algebraicVariables[43] = voi < voi*constants[0];
    algebraicVariables[44] = pow(!constants[0], voi);
    algebraicVariables[45] = pow(pow(voi, constants[0]), voi);
    algebraicVariables[46] = pow(pow(voi, 1.0/constants[0]), voi);
    algebraicVariables[47] = pow(sin(voi), voi);
    algebraicVariables[48] = pow(pow(voi, constants[0]), 1.0/constants[0]);
    algebraicVariables[49] = pow(pow(voi, 1.0/constants[0]), 1.0/constants[0]);
    algebraicVariables[50] = pow(sin(voi), 1.0/constants[0]);
    algebraicVariables[51] = (voi > 5.5)?((voi > 5.5)?constants[0]:1.0):2.0;
    algebraicVariables[52] = ((voi > 5.5)?1.0:0.0)?constants[0]:2.0;
}
