# The content of this file was generated using the Python profile of libCellML 0.7.2.

from enum import Enum
from math import *


__version__ = "0.8.1"
LIBCELLML_VERSION = "0.7.2"

STATE_COUNT = 1
CONSTANT_COUNT = 1
COMPUTED_CONSTANT_COUNT = 1
ALGEBRAIC_VARIABLE_COUNT = 4

VOI_INFO = {"name": "t", "units": "dimensionless", "component": "c"}

STATE_INFO = [
    {"name": "x", "units": "dimensionless", "component": "c"}
]

CONSTANT_INFO = [
    {"name": "k", "units": "dimensionless", "component": "c"}
]

COMPUTED_CONSTANT_INFO = [
    {"name": "y3", "units": "dimensionless", "component": "c"}
]

ALGEBRAIC_VARIABLE_INFO = [
    {"name": "y1", "units": "dimensionless", "component": "c"},
    {"name": "y2", "units": "dimensionless", "component": "c"},
    {"name": "y4", "units": "dimensionless", "component": "c"},
    {"name": "y5", "units": "dimensionless", "component": "c"}
]


def create_states_array():
    return [nan]*STATE_COUNT


def create_constants_array():
    return [nan]*CONSTANT_COUNT


def create_computed_constants_array():
    return [nan]*COMPUTED_CONSTANT_COUNT


def create_algebraic_variables_array():
    return [nan]*ALGEBRAIC_VARIABLE_COUNT


def initialise_arrays(states, rates, constants, computed_constants, algebraic_variables):
    states[0] = 2.0
    constants[0] = 1.5
    computed_constants[0] = -2.0


def compute_computed_constants(voi, states, rates, constants, computed_constants, algebraic_variables):
    pass


def compute_rates(voi, states, rates, constants, computed_constants, algebraic_variables):
    rates[0] = 1.0


def compute_variables(voi, states, rates, constants, computed_constants, algebraic_variables):
    algebraic_variables[0] = voi+2.0
    algebraic_variables[1] = voi-2.0
    algebraic_variables[2] = voi+1.5e+3
    algebraic_variables[3] = constants[0]+voi
