cmake_minimum_required(VERSION 3.18)
project(PrintAllVariables)

get_cmake_property(VariablesNames VARIABLES)
list(SORT VariablesNames)
foreach(VarName ${VariablesNames})
    message(STATUS "${VarName} = ${${VarName}}")
endforeach()
