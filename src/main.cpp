#include <iostream>
#include <stdexcept>

#include "src/expression/binary_expression/binary_expression_addition/BinaryExpressionAddition.hpp"
#include "src/expression/binary_expression/binary_expression_division/BinaryExpressionDivision.hpp"
#include "src/expression/binary_expression/binary_expression_multiplication/BinaryExpressionMultiplication.hpp"
#include "src/expression/binary_expression/binary_expression_subtraction/BinaryExpressionSubtraction.hpp"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"


int main() {
    std::cout << "--- Variables ---" << std::endl;
    VariableInt a("a", 7);
    VariableInt b("b", 2);
    VariableFloat pi("pi", 3.14f);
    VariableBool flag("flag", true);
    a.printMethod();
    b.printMethod();
    pi.printMethod();
    flag.printMethod();

    std::cout << "--- Operators ---" << std::endl;
    VariableNumBase<int>* sum = a + b;
    sum->printMethod();
    delete sum;
    std::cout << "a > b: " << (a > b ? "true" : "false") << std::endl;

    std::cout << "--- Expressions ---" << std::endl;
    BinaryExpressionAddition<int> addition(&a, &b);
    BinaryExpressionSubtraction<int> subtraction(&a, &b);
    BinaryExpressionMultiplication<int> multiplication(&addition, &subtraction);
    BinaryExpressionDivision<int> division(&multiplication, &b);
    std::cout << "a + b = " << addition.evaluate() << std::endl;
    std::cout << "a - b = " << subtraction.evaluate() << std::endl;
    std::cout << "(a + b) * (a - b) = " << multiplication.evaluate() << std::endl;
    std::cout << "(a + b) * (a - b) / b = " << division.evaluate() << std::endl;

    std::cout << "--- Expressions follow their variables ---" << std::endl;
    a += b;
    std::cout << "a += b, now a + b = " << addition.evaluate() << std::endl;

    std::cout << "--- Clone ---" << std::endl;
    ExpressionBase<int>* copy = a.clone();
    copy->printMethod();
    delete copy;

    std::cout << "--- Division by zero ---" << std::endl;
    VariableInt zero("zero", 0);
    BinaryExpressionDivision<int> invalid(&a, &zero);
    try {
        invalid.evaluate();
    } catch (const std::runtime_error& error) {
        std::cout << "Error: " << error.what() << std::endl;
    }

    return 0;
}
