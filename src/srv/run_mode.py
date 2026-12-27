from enum import Enum


# interpreting the program or making an executable file from it
class RunMode(str, Enum):
    INTERPRET = "interpret"
    COMPILE = "compile"
