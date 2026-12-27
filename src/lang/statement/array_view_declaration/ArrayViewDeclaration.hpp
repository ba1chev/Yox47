#pragma once

#include <cstddef>
#include <type_traits>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/semantic/semantic_array/SemanticArray.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_struct_array/SemanticStructArray.h"


// a hidden array without its own elements
// used when an array from a structure is given to a function
// T is the type of the elements, StructAddress for structures
template <class T>
class ArrayViewDeclaration: public StatementBase {
private:
    size_t size = 0;
    size_t elementSize = 0;

public:
    ArrayViewDeclaration(const size_t size, const size_t elementSize);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
ArrayViewDeclaration<T>::ArrayViewDeclaration(const size_t size, const size_t elementSize):
    StatementBase() {
    this->size = size;
    this->elementSize = elementSize;
}

template <class T>
StatementResult ArrayViewDeclaration<T>::execute(SemanticCallStack& stack) {
    if constexpr (std::is_same<T, StructAddress>::value) {
        stack.pushVariable(new SemanticStructArray(this->size, this->elementSize, false));
    } else {
        stack.pushVariable(new SemanticArray<T>(this->size, false));
    }
    return StatementResult::Normal;
}

template <class T>
StatementBase* ArrayViewDeclaration<T>::clone() const {
    return new ArrayViewDeclaration<T>(*this);
}

template <class T>
StatementType ArrayViewDeclaration<T>::getStatementType() const {
    return StatementType::ArrayViewDeclaration;
}

template <class T>
void ArrayViewDeclaration<T>::compile(CodeGenerator& generator) {
    generator.createArrayView();
}
