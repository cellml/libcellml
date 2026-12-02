# The content of this file was generated using the Python profile of libCellML 0.7.2.

from enum import Enum
from math import *


__version__ = "0.8.1"
LIBCELLML_VERSION = "0.7.2"

STATE_COUNT = 1
CONSTANT_COUNT = 1
COMPUTED_CONSTANT_COUNT = 1
ALGEBRAIC_VARIABLE_COUNT = 12

VOI_INFO = {"name": "t", "units": "dimensionless", "component": "c"}

STATE_INFO = [
    {"name": "x", "units": "dimensionless", "component": "c"}
]

CONSTANT_INFO = [
    {"name": "x0", "units": "dimensionless", "component": "c"}
]

COMPUTED_CONSTANT_INFO = [
    {"name": "x6", "units": "dimensionless", "component": "c"}
]

ALGEBRAIC_VARIABLE_INFO = [
    {"name": "x1", "units": "dimensionless", "component": "c"},
    {"name": "x2", "units": "dimensionless", "component": "c"},
    {"name": "x3", "units": "dimensionless", "component": "c"},
    {"name": "x4", "units": "dimensionless", "component": "c"},
    {"name": "x5", "units": "dimensionless", "component": "c"},
    {"name": "x7", "units": "dimensionless", "component": "c"},
    {"name": "x8", "units": "dimensionless", "component": "c"},
    {"name": "x9", "units": "dimensionless", "component": "c"},
    {"name": "x10", "units": "dimensionless", "component": "c"},
    {"name": "x11", "units": "dimensionless", "component": "c"},
    {"name": "x12", "units": "dimensionless", "component": "c"},
    {"name": "x13", "units": "dimensionless", "component": "c"}
]


def lt_func(x, y):
    return 1.0 if x < y else 0.0


def gt_func(x, y):
    return 1.0 if x > y else 0.0


def and_func(x, y):
    return 1.0 if bool(x) & bool(y) else 0.0


def or_func(x, y):
    return 1.0 if bool(x) | bool(y) else 0.0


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


def compute_computed_constants(voi, states, rates, constants, computed_constants, algebraic_variables):
    computed_constants[0] = not_func(constants[0])


def compute_rates(voi, states, rates, constants, computed_constants, algebraic_variables):
    rates[0] = 1.0


def compute_variables(voi, states, rates, constants, computed_constants, algebraic_variables):
    algebraic_variables[0] = not_func(gt_func(voi, 5.5))
    algebraic_variables[1] = not_func(and_func(gt_func(voi, 5.5), lt_func(voi, 2.5)))
    algebraic_variables[2] = not_func(not_func(gt_func(voi, 5.5)))
    algebraic_variables[3] = and_func(not_func(gt_func(voi, 5.5)), lt_func(voi, 2.5))
    algebraic_variables[4] = 1.0 if not_func(gt_func(voi, 5.5)) else 0.0
    algebraic_variables[5] = not_func(voi+constants[0])
    algebraic_variables[6] = not_func(-voi)
    algebraic_variables[7] = not_func(voi*constants[0])
    algebraic_variables[8] = not_func(or_func(gt_func(voi, 5.5), constants[0]))
    algebraic_variables[9] = not_func(voi/constants[0])
    algebraic_variables[10] = not_func(1.0 if gt_func(voi, 5.5) else 0.0)
    algebraic_variables[11] = not_func(voi+constants[0])
