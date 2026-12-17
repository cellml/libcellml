# The content of this file was generated using the Python profile of libCellML 0.7.2.

from enum import Enum
from math import *


__version__ = "0.8.1"
LIBCELLML_VERSION = "0.7.2"

STATE_COUNT = 1
CONSTANT_COUNT = 2
COMPUTED_CONSTANT_COUNT = 0
ALGEBRAIC_VARIABLE_COUNT = 1

VOI_INFO = {"name": "t", "units": "dimensionless", "component": "c"}

STATE_INFO = [
    {"name": "x", "units": "dimensionless", "component": "c"}
]

CONSTANT_INFO = [
    {"name": "a", "units": "dimensionless", "component": "c"},
    {"name": "b", "units": "dimensionless", "component": "c"}
]

COMPUTED_CONSTANT_INFO = [
]

ALGEBRAIC_VARIABLE_INFO = [
    {"name": "y", "units": "dimensionless", "component": "c"}
]


def max(x, y):
    return x if x > y else y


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
    constants[0] = 2.0
    constants[1] = 3.0


def compute_computed_constants(voi, states, rates, constants, computed_constants, algebraic_variables):
    pass


def compute_rates(voi, states, rates, constants, computed_constants, algebraic_variables):
    rates[0] = 1.0


def compute_variables(voi, states, rates, constants, computed_constants, algebraic_variables):
    algebraic_variables[0] = max(voi, constants[0])
