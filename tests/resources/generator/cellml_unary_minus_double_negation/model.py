# The content of this file was generated using the Python profile of libCellML 0.7.2.

from enum import Enum
from math import *


__version__ = "0.8.1"
LIBCELLML_VERSION = "0.7.2"

STATE_COUNT = 1
CONSTANT_COUNT = 1
COMPUTED_CONSTANT_COUNT = 4
ALGEBRAIC_VARIABLE_COUNT = 53

VOI_INFO = {"name": "t", "units": "dimensionless", "component": "c"}

STATE_INFO = [
    {"name": "x", "units": "dimensionless", "component": "c"}
]

CONSTANT_INFO = [
    {"name": "x0", "units": "dimensionless", "component": "c"}
]

COMPUTED_CONSTANT_INFO = [
    {"name": "x2", "units": "dimensionless", "component": "c"},
    {"name": "x3", "units": "dimensionless", "component": "c"},
    {"name": "x9", "units": "dimensionless", "component": "c"},
    {"name": "x52", "units": "dimensionless", "component": "c"}
]

ALGEBRAIC_VARIABLE_INFO = [
    {"name": "x1", "units": "dimensionless", "component": "c"},
    {"name": "x4", "units": "dimensionless", "component": "c"},
    {"name": "x5", "units": "dimensionless", "component": "c"},
    {"name": "x6", "units": "dimensionless", "component": "c"},
    {"name": "x7", "units": "dimensionless", "component": "c"},
    {"name": "x8", "units": "dimensionless", "component": "c"},
    {"name": "x10", "units": "dimensionless", "component": "c"},
    {"name": "x11", "units": "dimensionless", "component": "c"},
    {"name": "x12", "units": "dimensionless", "component": "c"},
    {"name": "x13", "units": "dimensionless", "component": "c"},
    {"name": "x14", "units": "dimensionless", "component": "c"},
    {"name": "x15", "units": "dimensionless", "component": "c"},
    {"name": "x16", "units": "dimensionless", "component": "c"},
    {"name": "x17", "units": "dimensionless", "component": "c"},
    {"name": "x18", "units": "dimensionless", "component": "c"},
    {"name": "x19", "units": "dimensionless", "component": "c"},
    {"name": "x20", "units": "dimensionless", "component": "c"},
    {"name": "x21", "units": "dimensionless", "component": "c"},
    {"name": "x22", "units": "dimensionless", "component": "c"},
    {"name": "x23", "units": "dimensionless", "component": "c"},
    {"name": "x24", "units": "dimensionless", "component": "c"},
    {"name": "x25", "units": "dimensionless", "component": "c"},
    {"name": "x26", "units": "dimensionless", "component": "c"},
    {"name": "x27", "units": "dimensionless", "component": "c"},
    {"name": "x28", "units": "dimensionless", "component": "c"},
    {"name": "x29", "units": "dimensionless", "component": "c"},
    {"name": "x30", "units": "dimensionless", "component": "c"},
    {"name": "x31", "units": "dimensionless", "component": "c"},
    {"name": "x32", "units": "dimensionless", "component": "c"},
    {"name": "x33", "units": "dimensionless", "component": "c"},
    {"name": "x34", "units": "dimensionless", "component": "c"},
    {"name": "x35", "units": "dimensionless", "component": "c"},
    {"name": "x36", "units": "dimensionless", "component": "c"},
    {"name": "x37", "units": "dimensionless", "component": "c"},
    {"name": "x38", "units": "dimensionless", "component": "c"},
    {"name": "x39", "units": "dimensionless", "component": "c"},
    {"name": "x40", "units": "dimensionless", "component": "c"},
    {"name": "x41", "units": "dimensionless", "component": "c"},
    {"name": "x42", "units": "dimensionless", "component": "c"},
    {"name": "x43", "units": "dimensionless", "component": "c"},
    {"name": "x44", "units": "dimensionless", "component": "c"},
    {"name": "x45", "units": "dimensionless", "component": "c"},
    {"name": "x46", "units": "dimensionless", "component": "c"},
    {"name": "x47", "units": "dimensionless", "component": "c"},
    {"name": "x48", "units": "dimensionless", "component": "c"},
    {"name": "x49", "units": "dimensionless", "component": "c"},
    {"name": "x50", "units": "dimensionless", "component": "c"},
    {"name": "x51", "units": "dimensionless", "component": "c"},
    {"name": "x53", "units": "dimensionless", "component": "c"},
    {"name": "x54", "units": "dimensionless", "component": "c"},
    {"name": "x55", "units": "dimensionless", "component": "c"},
    {"name": "x56", "units": "dimensionless", "component": "c"},
    {"name": "x57", "units": "dimensionless", "component": "c"}
]


def lt_func(x, y):
    return 1.0 if x < y else 0.0


def gt_func(x, y):
    return 1.0 if x > y else 0.0


def and_func(x, y):
    return 1.0 if bool(x) & bool(y) else 0.0


def not_func(x):
    return 1.0 if not bool(x) else 0.0


def create_states_array():
    return [nan]*STATE_COUNT


def create_constants_array():
    return [nan]*CONSTANT_COUNT


def create_computed_constants_array():
    return [nan]*COMPUTED_CONSTANT_COUNT


def create_algebraic_variables_array():
    return [nan]*ALGEBRAIC_VARIABLE_COUNT


def initialise_arrays(states, rates, constants, computed_constants, algebraic_variables):
    states[0] = 0.0
    constants[0] = 3.0
    computed_constants[2] = -3.0


def compute_computed_constants(voi, states, rates, constants, computed_constants, algebraic_variables):
    computed_constants[0] = constants[0]
    computed_constants[1] = -constants[0]
    computed_constants[3] = pow(not_func(constants[0]), 1.0/constants[0])


def compute_rates(voi, states, rates, constants, computed_constants, algebraic_variables):
    rates[0] = 1.0


def compute_variables(voi, states, rates, constants, computed_constants, algebraic_variables):
    algebraic_variables[0] = voi+constants[0]
    algebraic_variables[1] = voi-constants[0]
    algebraic_variables[2] = voi+constants[0]
    algebraic_variables[3] = voi-constants[0]
    algebraic_variables[4] = voi+3.0
    algebraic_variables[5] = voi-3.0
    algebraic_variables[6] = voi+(voi+constants[0])
    algebraic_variables[7] = voi+(voi-constants[0])
    algebraic_variables[8] = voi+voi*constants[0]
    algebraic_variables[9] = voi+gt_func(voi, 5.5)
    algebraic_variables[10] = voi*(voi+constants[0])
    algebraic_variables[11] = voi/(voi*constants[0])
    algebraic_variables[12] = (voi-constants[0])*voi
    algebraic_variables[13] = voi-(voi+constants[0])
    algebraic_variables[14] = -(voi+constants[0])
    algebraic_variables[15] = not_func(voi+constants[0])
    algebraic_variables[16] = and_func(gt_func(voi, 5.5), constants[0])
    algebraic_variables[17] = constants[0]-voi
    algebraic_variables[18] = voi+and_func(gt_func(voi, 5.5), constants[0])
    algebraic_variables[19] = voi+(constants[0] if gt_func(voi, 5.5) else 1.0)
    algebraic_variables[20] = voi+(voi+constants[0])
    algebraic_variables[21] = voi+voi*constants[0]
    algebraic_variables[22] = voi*(voi*constants[0])
    algebraic_variables[23] = voi*(voi/constants[0])
    algebraic_variables[24] = lt_func(voi, gt_func(voi, 5.5))
    algebraic_variables[25] = constants[0] if gt_func(voi, 5.5) else 1.0
    algebraic_variables[26] = voi+constants[0]
    algebraic_variables[27] = sin(voi+constants[0])
    algebraic_variables[28] = pow(voi+constants[0], voi*constants[0])
    algebraic_variables[29] = sqrt(voi+constants[0])
    algebraic_variables[30] = pow(voi+constants[0], 1.0/(voi*constants[0]))
    algebraic_variables[31] = voi*and_func(gt_func(voi, 5.5), constants[0])
    algebraic_variables[32] = voi*not_func(constants[0])
    algebraic_variables[33] = voi*pow(voi, constants[0])
    algebraic_variables[34] = voi*pow(voi, 1.0/constants[0])
    algebraic_variables[35] = voi*(constants[0] if gt_func(voi, 5.5) else 1.0)
    algebraic_variables[36] = voi+(voi-constants[0])
    algebraic_variables[37] = lt_func(gt_func(voi, 5.5), constants[0])
    algebraic_variables[38] = lt_func(and_func(gt_func(voi, 5.5), constants[0]), constants[0])
    algebraic_variables[39] = lt_func(constants[0] if gt_func(voi, 5.5) else 1.0, constants[0])
    algebraic_variables[40] = lt_func(voi+constants[0], voi)
    algebraic_variables[41] = lt_func(voi, and_func(gt_func(voi, 5.5), constants[0]))
    algebraic_variables[42] = lt_func(voi, constants[0] if gt_func(voi, 5.5) else 1.0)
    algebraic_variables[43] = lt_func(voi, voi*constants[0])
    algebraic_variables[44] = pow(not_func(constants[0]), voi)
    algebraic_variables[45] = pow(pow(voi, constants[0]), voi)
    algebraic_variables[46] = pow(pow(voi, 1.0/constants[0]), voi)
    algebraic_variables[47] = pow(sin(voi), voi)
    algebraic_variables[48] = pow(pow(voi, constants[0]), 1.0/constants[0])
    algebraic_variables[49] = pow(pow(voi, 1.0/constants[0]), 1.0/constants[0])
    algebraic_variables[50] = pow(sin(voi), 1.0/constants[0])
    algebraic_variables[51] = (constants[0] if gt_func(voi, 5.5) else 1.0) if gt_func(voi, 5.5) else 2.0
    algebraic_variables[52] = constants[0] if (1.0 if gt_func(voi, 5.5) else 0.0) else 2.0
